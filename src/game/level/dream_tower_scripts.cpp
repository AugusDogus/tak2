// Script natives of the Dream Tower and its boss fight, after a few general ones for actors.
#define OWNS_800278C0
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/path.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/water.h"
#include "game/world.h"

// Where a ray meets the water.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    GP(WaterMesh) mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

// Numbers of the first and last floor piece in a range, 255 for none.
struct FloorRange {
    U8 first, last;
};

enum { kNumWallPieces = 35 };

extern "C" {
extern FloorRange lbl_80390D50[kNumWallPieces][2];  // the floor pieces that hold each wall piece
int GetActorTypeId(const char* name) asm("ActorTypeIdFromName");
CSimple* FindActorByName(const char* name) asm("CActorMgr__FindSimpleByName");
CSimple* FindNearestActor(int* types, int count, CActor* from, CActor* except, int filter) asm("CActorMgr__FindNearestOfTypes");
Path* FindPath(PathManager* mgr, const char* name, int group) asm("PathManager__FindPath");
PathManager* GetPathManager() asm("GetPathMgr");
// The strength swings from min to max with the sine of an angle; without a lifetime the wind stays.
int CreateWind(Vec3f* dir, int flags, int effects, int type, float strength, float angle, float angleStep, float min, float max,
               float damping, float lifetime) asm("GlobalWind__Spawn");
}

// Vertical segment through a point.
struct VerticalSegment : Segment {
    VerticalSegment(const Vec3f& c, float h) : Segment(c, c) { a.y = c.y + h; b.y = c.y - h; }
};

static inline void PopVector(ts_Actor* ts, int thread, Vec3f& v) {
    v.x = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.z = ts_PopFloat(ts, thread);
}

// Not an inline function: that gives other code.
#define IN_RANGE(r, piece) ((r).first <= (piece) && (r).last >= (piece))

static inline bool IsRemoved(const CActor* actor) {
    bool removed = false;
    if (actor->dying != 0 && actor->holdCount <= 0) removed = true;
    return removed;
}

extern "C" {

// Pushes the centre of the bounding sphere of the model.
void Actor__GetColSpherePos(ts_Actor* ts, int thread) {
    Vec3f center = ts_PopActor(ts, thread, 0)->ts->center;
    Vec3f* c = &center;
    ts_PushFloat(ts, thread, center.x);
    ts_PushFloat(ts, thread, c->y);
    ts_PushFloat(ts, thread, c->z);
}

// Arguments: actor, direction in its space. Pushes the direction in world space.
void Actor__VectorAtBodyToWorld(ts_Actor* ts, int thread) {
    Vec3f dir;
    Vec3f* d = &dir;
    CActor* actor = ts_PopActor(ts, thread, 0);
    dir.x = ts_PopFloat(ts, thread);
    d->y = ts_PopFloat(ts, thread);
    d->z = ts_PopFloat(ts, thread);
    dir = *d * actor->rot;
    ts_PushFloat(ts, thread, dir.x);
    ts_PushFloat(ts, thread, d->y);
    ts_PushFloat(ts, thread, d->z);
}

// Arguments: actor, 1 to hide it with its shadow and take it out of the collision, 0 to show it.
void Simple__HidePtr(ts_Actor* ts, int thread) {
    int hide = 1;
    CActor* actor = ts_PopActor(ts, thread, 0);
    if (ts_PopInt(ts, thread) == 0) hide = 0;
    actor->Actor_v11(hide);
    CSimple__HideShadow(actor, hide);
    if (hide) CProtagonist__DisableCollision(actor);
    else CProtagonist__EnableCollision(actor);
}

// Arguments: offset in the space of the actor that runs the script, size of the splash (0 to 3).
// Makes a splash on the water at most 5 above or below that point.
void Simple__CreateSplash(ts_Actor* ts, int thread) {
    Vec3f offset;
    PopVector(ts, thread, offset);
    int kind;
    switch (ts_PopInt(ts, thread)) {
    case 0:
    default: kind = 0; break;
    case 1: kind = 1; break;
    case 2: kind = 2; break;
    case 3: kind = 3; break;
    }
    CActor* self = ts->actorInfo.actor;
    Vec3f pos = self->Pos() + offset * self->Rot();
    VerticalSegment ray(pos, 5.0f);
    WaterHit hit;
    if (Water__CastSegment(gWater, &ray, &hit, 0) || Water__CastSegmentPools(gSplashes, &ray, &hit, 0) != -1) {
        if (gLevels[gWorld->setup->level].water == 2) hit.pos.y += 0.1f;
        SplashSpawner__Spawn(gWorld->splashes, kind, &hit.pos);
    }
}

void Simple__SetBoundingSphereRadius(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    actor->boundingRadius = ts_PopFloat(ts, thread);
    CSimple__UpdateInstanceBounds((char*)actor);
}

// Arguments: x of the tower axis, height above the player, z of the axis. Puts the camera of the player on the
// opposite side of the axis.
void DreamTower__SetStageOneCamera(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float height = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    CAvatar* player = gWorld->GetPlayer(0);
    CCameraMgr* camera = player->camera;
    Vec3f v(0.0f, 0.0f, 0.0f);
    Vec3f& eye = v;
    ActorInterface& body = *player;
    v = body.ActorInterface_v07(eye);
    Vec3f away(x, eye.y, z);
    Vec3f axis(x, eye.y, z);
    away = eye - away;
    v = axis - away;
    eye.y += height;
    camera->SetMode(kSpectatorCam);
    Camera* spectator = camera->stack.cur;
    SpectatorCamera__SetTarget(spectator, player);
    SpectatorCamera__SetEye(spectator, &v);
    CWorld__SetScreenEffect(2);
}

void Effect__SetFullScreenEffect(ts_Actor* ts, int thread) { CWorld__SetScreenEffect(ts_PopInt(ts, thread)); }

// The same arguments. Keeps the camera 11 away from the axis, and takes the follow camera along.
void DreamTower__UpdateStageOneCamera(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float height = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    CAvatar* player = gWorld->GetPlayer(0);
    CCameraMgr* camera = player->camera;
    Vec3f v(0.0f, 0.0f, 0.0f);
    Vec3f* eye = &v;
    ActorInterface& body = *player;
    v = body.ActorInterface_v07(*eye);
    Vec3f away(x, eye->y, z);
    Vec3f axis(x, eye->y, z);
    away = *eye - away;
    NormFast(away);
    away *= 11.0f;
    Vec3f pos = axis - away;
    v = pos;
    eye->y += height;
    char* spectator = CameraList__Find(&camera->stack, kSpectatorCam);
    SpectatorCamera__SetTarget(spectator, player);
    SpectatorCamera__SetEye(spectator, eye);
    if (camera->stack.CurrentId() == kSpectatorCam) {
        FollowCamera* follow = (FollowCamera*)CameraList__Find(&camera->stack, kFollowCam);
        follow->eye = v;
        FollowCamera__ComputeFocus(follow, &pos, 0.0f, 1);
    }
}

// Lets the camera of the player look at the player from a point.
void DreamTower__SetStageTwoCamera(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    CAvatar* player = gWorld->GetPlayer(0);
    CCameraMgr* camera = player->camera;
    Vec3f eye(x, y, z);
    camera->SetMode(kSpectatorCam);
    char* spectator = CameraList__Find(&camera->stack, kSpectatorCam);
    SpectatorCamera__SetTarget(spectator, player);
    SpectatorCamera__SetEye(spectator, &eye);
}

// Moves the path with this name into the space of the spectator camera. The name is never freed.
void DreamTower__MoveSplineToCamera(ts_Actor* ts, int thread) {
    int owned = 0;
    char* name = ts_PopString(ts, thread, &owned);
    Path* path = FindPath(GetPathManager(), name, -1);
    CAvatar* player = gWorld->GetPlayer(0);
    Mtx44 view;
    Mtx44 place;
    ((Camera*)CameraList__Find(&player->camera->stack, kSpectatorCam))->ComputeMatrix(&view);
    Matrix__InvertAffine(&view, &place);
    CopiedBezierPath__Transform((int)path, &place);
}

// Turns the fall of the player on or off: a wind from below, an updraft that reaches 10 up and down, and no shadow.
void DreamTower__TurnOnFallingEffect(ts_Actor* ts, int thread) {
    int on = ts_PopInt(ts, thread);
    CAvatar* player = gWorld->GetPlayer(0);
    if (on) {
        Vec3f wind(0.0f, 20.0f, 0.0f);
        CreateWind(&wind, 0, 0, 0, 0.7f, 0.0f, 3.0f, 0.5f, 1.5f, 0.0f, 0.0f);
        Vec3f* pos = &player->pos;
        float y = pos->y;
        CAvatar__SetUpdraft((char*)player, 0.0f, y - 10.0f, y + 10.0f, pos);
        ShadowMgr__SetInstanceShadowEnabled(player->ts, 0);
    } else {
        WindMgr__FreeAll();
        Vec3f pos(0.0f, 0.0f, 0.0f);
        CAvatar__SetUpdraft((char*)player, -1.0f, 0.0f, 0.0f, &pos);
        ShadowMgr__SetInstanceShadowEnabled(player->ts, 1);
    }
}

// Pushes a point on the path "shot_curve" ahead of the player: the player's horizontal speed * 5 / argument farther
// along the path than the player.
void DreamTower__FireWeaponLead(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Path* path = FindPath(GetPathManager(), "shot_curve", -1);
    CAvatar* player = gWorld->GetPlayer(0);
    Vec3f vel = player->vel;
    Vec3f* v = &vel;
    float lead = sqrtf(vel.x * vel.x + v->z * v->z) * 5.0f / speed;
    Path__SetMeasureHeight(path, 1);
    float distance = path->GetNearestDistance(player->pos);
    Vec3f target = path->EvaluateAtDistance(distance + lead);
    ts_PushFloat(ts, thread, target.x);
    ts_PushFloat(ts, thread, target.y);
    ts_PushFloat(ts, thread, target.z);
}

// Breaks the tower at the floor piece nearest to the actor that runs the script. With the argument 0 only that piece and
// the one after it break. Otherwise each wall piece over it breaks with all floor pieces that hold it and the pieces 20
// to 26 before, and all pieces before those disappear.
void DreamTower__BigDestruction(ts_Actor* ts, int thread) {
    char name[16];
    int whole = ts_PopInt(ts, thread);
    CActor* self = ts->actorInfo.actor;
    int type = GetActorTypeId("drmtwrexploder");
    CSimple* nearest = FindNearestActor(&type, 1, self, 0, 0);
    if (!nearest) return;
    InstanceInfo* info = nearest->ts->info;
    // The result for a wall piece is not used.
    if (info->name[0] == 'W') FindNearestActor(&type, 1, self, nearest, 0);
    Vec3f push(0.0f, 2.0f, 0.0f);
    int piece = atoi(info->name + 9) + 1;   // after "FLR_break"
    int i, j;
    CSimple* actor;
    if (whole) {
        for (i = 0; i < kNumWallPieces; i++) {
            if (IN_RANGE(lbl_80390D50[i][0], piece) || IN_RANGE(lbl_80390D50[i][1], piece)) {
                sprintf(name, "Wall_piece%d", i);
                actor = FindActorByName(name);
                if (actor) CExploder__Break(actor, &push);
            }
            if (IN_RANGE(lbl_80390D50[i][0], piece)) {
                for (j = lbl_80390D50[i][0].last; j > 0 && j >= lbl_80390D50[i][0].first; j--) {
                    sprintf(name, "FLR_break%d", j);
                    actor = FindActorByName(name);
                    if (actor) CExploder__Break(actor, &push);
                }
                for (j = piece - 20; j > 0 && j > piece - 27; j--) {
                    sprintf(name, "FLR_break%d", j);
                    actor = FindActorByName(name);
                    if (actor) CExploder__Break(actor, &push);
                }
                for (j = lbl_80390D50[i][0].last - 1; j > 0; j--) {
                    sprintf(name, "FLR_break%d", j);
                    actor = FindActorByName(name);
                    if (actor && !IsRemoved(actor)) {
                        CExploder__RemoveBroken(actor, 0.0f);
                        CActor__MarkForDeath(actor, 0.0f);
                    }
                }
            }
            if (IN_RANGE(lbl_80390D50[i][1], piece)) {
                for (j = lbl_80390D50[i][1].last; j > 0 && j >= lbl_80390D50[i][1].first; j--) {
                    sprintf(name, "FLR_break%d", j);
                    actor = FindActorByName(name);
                    if (actor) CExploder__Break(actor, &push);
                }
                for (j = piece - 20; j > 0 && j > piece - 27; j--) {
                    sprintf(name, "FLR_break%d", j);
                    actor = FindActorByName(name);
                    if (actor) CExploder__Break(actor, &push);
                }
                for (j = lbl_80390D50[i][1].last - 1; j > 0; j--) {
                    sprintf(name, "FLR_break%d", j);
                    actor = FindActorByName(name);
                    if (actor && !IsRemoved(actor)) {
                        CExploder__RemoveBroken(actor, 0.0f);
                        CActor__MarkForDeath(actor, 0.0f);
                    }
                }
            }
        }
    } else {
        int end = piece - 2;
        for (; piece > end; piece--) {
            sprintf(name, "FLR_break%d", piece);
            actor = FindActorByName(name);
            if (actor) CExploder__Break(actor, &push);
        }
    }
}

// Arguments: mover, target point, vertical speed at the start. Throws the mover and pushes the seconds that it flies.
void DreamTower__BallisticToTarget(ts_Actor* ts, int thread) {
    Vec3f target;
    Vec3f* to = &target;
    CMover* mover = (CMover*)ts_PopActor(ts, thread, 0);
    BallisticPath* ballistic = &mover->ballistic;
    target.x = ts_PopFloat(ts, thread);
    to->y = ts_PopFloat(ts, thread);
    to->z = ts_PopFloat(ts, thread);
    float up = ts_PopFloat(ts, thread);
    Vec3f* vel = &mover->vel;
    vel->Set(0.0f, up, 0.0f);
    MathUtil__StartBallisticPathTo(ballistic, &mover->CActor::pos, to, vel, 0, 0, mover->gravity);
    ts_PushFloat(ts, thread, ballistic->duration);
}

// Arguments: actor, name of the script. The name is never freed.
void Simple__AttachAIScript(ts_Actor* ts, int thread) {
    int owned = 0;
    CActor* actor = ts_PopActor(ts, thread, 0);
    char* name = ts_PopString(ts, thread, &owned);
    AnimScript__LoadActorThread(actor->ts, name, 0);
}
}

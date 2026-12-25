// Script natives of the spectator camera, of the bolas and its grapnel, and of the flexible camera with its behaviours.
#define OWNS_80023728
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/world.h"

static inline int NumPlayers(CWorld* world) { return world->setup->numPlayers; }

extern "C" {
extern F32 lbl_80406F8C;            // 180 / pi

// Arguments: on, position of the camera, name of the actor it looks at. Without such an actor each camera looks at its
// player. Off returns to the follow camera.
void Camera__SetSpectatorMode(ts_Actor* ts, int thread) {
    int on = ts_PopInt(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    int owned = 0;
    char* target = CActorMgr__FindSimpleByName(ts_PopString(ts, thread, &owned));
    Vec3f eye;
    for (int i = 0; i < NumPlayers(gWorld); i++) {
        CAvatar* avatar = gWorld->GetPlayer(i);
        CCameraMgr* camera = avatar->camera;
        if (on) {
            if (target) {
                eye.Set(x, y, z);
                camera->SetMode(kSpectatorCam);
                Camera* spectator = camera->GetStack().cur;
                SpectatorCamera__SetTarget(spectator, target);
                SpectatorCamera__SetEye(spectator, &eye);
            } else {
                eye.Set(x, y, z);
                camera->SetMode(kSpectatorCam);
                Camera* spectator = camera->GetStack().cur;
                SpectatorCamera__SetTarget(spectator, avatar);
                SpectatorCamera__SetEye(spectator, &eye);
            }
        } else {
            camera->SetMode(kFollowCam);
        }
    }
}

// The grey rope of the bolas: creates it or shows it again.
void BolasCreateSwoosh(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    Color color = { 0xB9, 0xB9, 0xB9, 0xFF };
    if (!avatar->tether) avatar->tether = (char*)SwooshStreak__CreateManual(2, &color, 0, 0.3f, 5.0f, 100.0f);
    else SwooshStreak__Start((unsigned)avatar->tether);
}

void BolasDeleteSwoosh(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    if (avatar->tether) SwooshStreak__Stop((unsigned)avatar->tether, 1);
    if (avatar->tetherTarget) avatar->tetherTarget = 0;
}
}

static inline int IsProtagonist(CActor* actor) {
    for (ActorListNode* n = gActorMgr->protagonists.head; n; n = n->next)
        if (actor == n->actor) return 1;
    return 0;
}
static inline int IsDying(const CActor* actor) {
    int dying = 0;
    if (actor->dying && actor->holdCount <= 0) dying = 1;
    return dying;
}
static inline Vec3f Center(const CSimple* actor) { return actor->obbCenter; }

extern "C" {
// Pulls on what the bolas holds: a grunt or an imp loses its shield, and without one it flies to a point 2 m in front of
// the avatar; a blobbie with bCanGrapple and a grapnel pole pull the avatar to them.
void BolasGrapnelPull(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    CAvatar__HideTether((char*)avatar);
    CSimple* target = (CSimple*)avatar->tetherTarget;
    avatar->tetherTarget = 0;
    if (!target) return;
    if (!IsProtagonist(target)) return;
    if (IsDying(target)) return;
    Vec3f& from = avatar->pos;
    float above = from.y - target->pos.y;

    int pull = 0;
    switch (target->actorType) {
    case ACTOR_NIGHTMAREIMP:
    case ACTOR_TIKIMENGRUNT:
        if (target->actorType == ACTOR_TIKIMENGRUNT) {
            CEnemy* enemy = (CEnemy*)target;
            if (enemy->gravity >= 0.0f) return;
            if (enemy->state == 0x10) return;
            if (enemy->state == 0x11) return;
        }
        if (CEnemy__HasShield((char*)target)) {
            CEnemy__DropShield((char*)target);
        } else {
            Vec3f goal = avatar->pos;
            MathUtil__OffsetPointXZByAngle(avatar->yaw * lbl_80406F8C, 2.0f, &avatar->pos, &goal);
            if (above > 0.5f) CMover__JumpTo((char*)target, &goal, 6.0f);
            else CMover__JumpTo((char*)target, &goal, 3.0f);
        }
        break;
    case ACTOR_BLOBBIE:
        pull = ts_GetVarInt(target->ts, TS_THREAD_AI, "bCanGrapple") != 0;
        break;
    case ACTOR_GRAPNEL_POLE:
        pull = 1;
        break;
    }
    if (pull) {
        Vec3f goal = Center(target);
        Vec3f d = goal - avatar->pos;
        float height = (d.Length() - 10.0f) * 0.1375f + 0.25f;
        height = Max(height, 0.25f);
        height = Min(height, 3.0f);
        CAvatar__JumpToAboveBoth(avatar, &goal, height);
        ((AvatarModeRoam*)avatar->modes[AVATAR_MODE_ROAM])->goTo.target = target;
    }
}

// Arguments: seconds to fade out, FCBStage.
void FlexibleCamera__RemoveAllBehaviors(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    int stage = ts_PopInt(ts, thread);
    FlexibleCamera__RemoveBehaviors(gWorld->flexibleCameras, stage, seconds);
}

// Arguments: FCBStage, weight, seconds to fade in, the behaviour from one of the functions below.
void FlexibleCamera__AddBehavior(ts_Actor* ts, int thread) {
    int stage = ts_PopInt(ts, thread);
    float weight = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    FCB_Behavior* behavior = (FCB_Behavior*)ts_PopInt(ts, thread);
    FlexibleCamera__AddBehavior_80106BA0(gWorld->flexibleCameras, stage, behavior, weight, seconds);
}
}

inline FCB_CollisionSphere::FCB_CollisionSphere(float r) {
    radius = r;
    noCollide = CSurfaceTable__FindType(gSurfaces, "CamNoCollide", -1);
}
inline FCB_DoubleCollisionSphere::FCB_DoubleCollisionSphere(float r, float outer, float push) : FCB_CollisionSphere(r) {
    outerRadius = outer;
    outerPush = push;
}

extern "C" {
// The rest push a new behaviour. Its members are the arguments.
void FlexibleCamera__CreateFCB_MassMovement(ts_Actor* ts, int thread) {
    float mass = ts_PopFloat(ts, thread);
    float damping = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    ts_PushInt(ts, thread, (int)new FCB_MassMovement(mass, damping, power));
}

void FlexibleCamera__CreateFCB_CollisionSphere(ts_Actor* ts, int thread) {
    float radius = ts_PopFloat(ts, thread);
    ts_PushInt(ts, thread, (int)new FCB_CollisionSphere(radius));
}

// The behaviour keeps the pointer to the name, also if the name is freed here.
void FlexibleCamera__CreateFCB_SplineBased(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    float lead = ts_PopFloat(ts, thread);
    FCB_SplineBased* behavior = new FCB_SplineBased(name, lead);
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)behavior);
}

void FlexibleCamera__CreateFCB_LineOfSite(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    float height = ts_PopFloat(ts, thread);
    ts_PushInt(ts, thread, (int)new FCB_LineOfSite(distance, height));
}

void FlexibleCamera__CreateFCB_DoubleCollisionSphere(ts_Actor* ts, int thread) {
    float radius = ts_PopFloat(ts, thread);
    float outerRadius = ts_PopFloat(ts, thread);
    float outerPush = ts_PopFloat(ts, thread);
    ts_PushInt(ts, thread, (int)new FCB_DoubleCollisionSphere(radius, outerRadius, outerPush));
}
}

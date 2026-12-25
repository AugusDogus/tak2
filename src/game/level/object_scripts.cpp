// Script natives of single objects: sheep, exploders, tilting platforms, paths and orbs, explosions, spawn generators.
#define OWNS_8001B15C
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"
#include "game/variables.h"
#include "game/world.h"

extern "C" {
extern S32 lbl_80405F88;                // state of the random numbers
int SpawnEffect(const char* name, const Vec3f* pos, const Vec3f* up, int, int, float, float, int, float, float, int, int, int, int)
    asm("ParticleEffect__Spawn");
void ShakeCamera(float seconds, float amplitude, float speed, float near, float far, CCameraMgr* camera, Vec3f pos) asm("CCameraMgr__ShakeFrom");

void Sheep__IsActorSheep(ts_Actor* ts, int thread) {
    CSimple* actor = (CSimple*)ts_PopActor(ts, thread, 0);
    if (IsType(actor, kClass_Mover) && actor->actorType == ACTOR_SHEEP) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}
}

// A rectangle, a segment or a box on the ground plane, for a search in the tree of the entities.
struct SearchArea {
    S32 kind;                           // as in StageVolume
    RectXZ rect;
    Vec3f start;
    Vec3f delta;
    Aabb box;

    void Update(Aabb* from) {
        RectXZ& r = rect;
        switch (kind) {
        case 1: {
            const Vec3f& p = start;
            const Vec3f& d = delta;
            if (d.x >= 0.0f) { r.minX = p.x; r.maxX = p.x + d.x; }
            else { r.minX = p.x + d.x; r.maxX = p.x; }
            if (d.z >= 0.0f) { r.minZ = p.z; r.maxZ = p.z + d.z; }
            else { r.minZ = p.z + d.z; r.maxZ = p.z; }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&r.minX, &from->lo.x);
            break;
        }
    }
    SearchArea* Updated(Aabb* from) { Update(from); return this; }
};

typedef GP(CStageEntity) EntityRef;
static inline void SetRect(RectXZ& r, float minX, float minZ, float maxX, float maxZ) { r.minX = minX; r.minZ = minZ; r.maxX = maxX; r.maxZ = maxZ; }
static inline S32 Count(const Array<EntityRef>& a) { return a.count; }
static inline EntityRef& At(const Array<EntityRef>& a, int i) { return a.data[i]; }
static inline CStageEntity* Deref(EntityRef* p) { return *p; }

// The tree of the entities, as CCollisionMgr holds it.
struct EntityTree {
    GP(SpatialTree) root;

    // The list belongs to the tree.
    void Find(GP(EntityRef)& list, RectXZ* r, S32& count) {
        SpatialTree* tree = root;
        tree->results.Clear();
        tree->Query(&tree->results, r);
        count = Count(tree->results);
        list = count ? &At(tree->results, 0) : 0;
    }
    S32 Get(GP(EntityRef)& list, SearchArea& area, Aabb* box) { S32 count; Find(list, &area.Updated(box)->rect, count); return count; }
};

static inline Vec3f operator-=(Vec3f& v, float s) { v = v - s; return v; }
static inline Vec3f operator+=(Vec3f& v, float s) { v = v + s; return v; }

extern "C" {
// Sends event 0x2007F to every sheep within half a metre that is less than 30 degrees off the heading of the actor.
void Sheep__MovingForward(ts_Actor* ts) {
    CActor* self = ts->actorInfo.actor;
    Vec3f pos = self->pos;
    Vec3f forward, lo, hi;
    forward = self->rot.Fwd();
    lo = self->pos;
    hi = self->pos;
    lo -= 0.5f;
    hi += 0.5f;
    SearchArea area;
    area.kind = 0;
    RectXZ& rect = area.rect;
    SetRect(rect, lo.x, lo.z, hi.x, hi.z);
    Aabb* box = &area.box;
    GP(EntityRef) list;
    int count = ((EntityTree*)&gCollision->entities)->Get(list, area, box);
    for (int i = 0; i < count; i++) {
        CSimple* other = (CSimple*)Deref(&list[i]);
        if (IsType(other, kClass_Mover) && other->actorType == ACTOR_SHEEP) {
            Vec3f otherPos = other->pos;
            Vec3f dir;
            Vec3f d = otherPos - pos;
            dir = d;
            dir.Normalize();
            forward.Normalize();
            if (Dot(dir, forward) > 0.866f) CEventDispatcher__SendTo(&gEvents, 0x2007F, 0, self, other);
        }
    }
}

void Env__IsThisMyName(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int same = strcasecmp(ts->actorInfo.actor->ts->info->name, name) == 0;
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, same);
}

// The exploder does not come back while it has an actor here.
void Exploder__SetActorSpawnedFromScript(ts_Actor* ts, int thread) {
    ((CExploder*)PORT_ADDR(ts->actorInfo.actor))->respawnBlocked = (S32)ts_PopActor(ts, thread, 0);
}

// Leans the avatar on a tilting platform against the slope, and pushes the angles, in radians, by which the platform
// should tilt under the avatar. Arguments: the avatar and the largest tilt in degrees, which is reached half way to the
// edge; 0 lets the avatar stand upright again.
void Tippy__CalcTiltAngle(ts_Actor* ts, int thread) {
    float maxTilt = ts_PopFloat(ts, thread);
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    Bone* root;
    int found;
    switch (gGame->guise) {
    case 0:
    default: found = Skeleton__FindBoneByName(avatar->ts->skeleton, &root, "Tak"); break;
    case 1: found = Skeleton__FindBoneByName(avatar->ts->skeleton, &root, "TakCat"); break;
    case 8: found = Skeleton__FindBoneByName(avatar->ts->skeleton, &root, "TakEagle"); break;
    case 2: found = Skeleton__FindBoneByName(avatar->ts->skeleton, &root, "TakDragon"); break;
    case 4: found = Skeleton__FindBoneByName(avatar->ts->skeleton, &root, "TakPiranha"); break;
    }
    if (!found) {
        root = 0;
        maxTilt = 0.0f;
    }
    if (maxTilt == 0.0f) {
        if (root) {
            root->local.SetIdentity();
            Bone__MarkTransformDirty(root);
        }
        ts_PushFloat(ts, thread, 0.0f);
        ts_PushFloat(ts, thread, 0.0f);
        return;
    }
    CSimple* self = (CSimple*)PORT_ADDR(ts->actorInfo.actor);
    Vec3f& angles = self->angles;
    Mtx33 turn;
    turn.SetRotY(angles.y - avatar->yaw);
    Vec3f lean = angles * turn;
    root->local.SetRotX(lean.x);
    {
        float z = lean.z;
        Mtx44& local = root->local;
        PORT_TEMP0(Mtx44, rollMtx);
        Mtx44* roll = &rollMtx;
        roll->SetRotZ(z);
        local.Mul(local, *roll);
    }
    Bone__MarkTransformDirty(root);

    float radius = LenXZ(self->box.box.hi);
    Vec3f d = avatar->pos - self->CActor::pos;
    float distance = LenXZ(d);
    float tilt = distance / (radius * 0.5f) * maxTilt;
    if (tilt > maxTilt) tilt = maxTilt;
    turn.SetRotY(-angles.y);
    d = d * turn;
    float x = 0.0f, z = 0.0f;
    if (distance != 0.0f) {
        x = tilt * d.z / distance * lbl_80406F88;
        z = tilt * -d.x / distance * lbl_80406F88;
    }
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, z);
}

// Pushes the place on a path that is nearest to a point, from 0 to 1.
void Path__TFromPoint(ts_Actor* ts, int thread) {
    Path* path = (Path*)ts_PopInt(ts, thread);
    Vec3f point;
    Vec3f* p = &point;
    p->x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    float distance = path->GetNearestDistance(point);
    ts_PushFloat(ts, thread, distance / CPath__GetLength(path));
}
}

// Approach of math/geom.h with the result in another variable, which the code needs.
static inline void StepSpeed(float& result, float speed, float goal) {
    if (speed > goal) {
        result = speed - 0.15f;
        if (result < goal) result = goal;
    } else if (speed < goal) {
        result = speed + 0.15f;
        if (result > goal) result = goal;
    } else {
        result = goal;
    }
}
static inline void SetSpeed(CFloater* self, float speed) {
    self->PathFollower_v16(speed);
    self->PathFollower_v15(speed);
}
// By value: the code copies the whole vector for each component.
static inline float CopyX(Vec3f v) { return v.x; }
static inline float CopyY(Vec3f v) { return v.y; }
static inline float CopyZ(Vec3f v) { return v.z; }

extern "C" {
// Keeps an orb ahead of the avatar on a path. Arguments: the speed, the places of the orb and of the avatar from 0 to 1,
// the wanted lead (-1 for none), the path, and the part of the speed that is kept while the lead is too small. Then the
// orb is also at least 1.1 times as fast as the avatar.
void PathORB__SetSpeed(ts_Actor* ts, int thread) {
    CFloater* self = (CFloater*)PORT_ADDR(ts->actorInfo.actor);
    float goal = ts_PopFloat(ts, thread);
    float orbT = ts_PopFloat(ts, thread);
    float avatarT = ts_PopFloat(ts, thread);
    float wantedLead = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    float scale = ts_PopFloat(ts, thread);
    float length = CPath__GetLength(path);
    float oldSpeed = self->speed;
    float lead = orbT * length - avatarT * length;
    float speed;
    if (lead > wantedLead || wantedLead == -1.0f) {
        StepSpeed(speed, oldSpeed, goal);
        SetSpeed(self, speed);
    } else if (lead < wantedLead) {
        CAvatar* avatar = gWorld->GetPlayer(0);
        float least = avatar->vel.Length() * 1.1f;
        float slow = goal * scale;
        if (slow < least) slow = least;
        StepSpeed(speed, oldSpeed, slow);
        if (slow < goal) speed = goal;
        SetSpeed(self, speed);
    }
}

// Pushes a number from the variable file worlds\<level>\<level>. Arguments: the section and the name.
// A name that is not in the file gives an undefined number.
void Get_LevelScriptValue(ts_Actor* ts, int thread) {
    char level[0x40];
    char path[0x80];
    int sectionOwned, nameOwned;
    float value;
    sprintf(level, CWorld__GetLevelDir(CWorld__GetInstance()));
    char* section = ts_PopString(ts, thread, &sectionOwned);
    char* name = ts_PopString(ts, thread, &nameOwned);
    CWorld__GetLevelFilePath(gWorld, path, level);
    CmdCon__RemoveContext(gConsole, section);
    CmdCon__SetContextScriptPath(gConsole, section, path);
    CConsole__BindFloat(1.0f, gConsole, section, name, &value, 0, 0, -1, 0);
    CConsole__ExecVarFile(gConsole, section);
    CmdCon__RemoveContext(gConsole, section);
    if (sectionOwned && section) delete[] section;
    if (nameOwned && name) delete[] name;
    ts_PushFloat(ts, thread, value);
}

// Arguments: name of the particle effect, position, inner radius, radius and power of the blast.
void Explode(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* effect = ts_PopString(ts, thread, &owned);
    Vec3f pos;
    Vec3f* p = &pos;
    p->x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    float innerRadius = ts_PopFloat(ts, thread);
    float radius = ts_PopFloat(ts, thread);
    float power = ts_PopFloat(ts, thread);
    SpawnEffect(effect, p, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    BlastEvent blast;
    blast.pos = pos;
    blast.knockUp = 1;
    blast.innerRadius = innerRadius;
    blast.radius = radius;
    blast.power = power;
    CEventDispatcher__SendToAll(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | EVENT_TO_LEVEL | EVENT_BLAST, &blast, self);
    ShakeCamera(0.6f, 0.25f, 20.0f, 3.0f, 15.0f, gCameraMgr, pos);
    if (owned) delete effect;
}

// Arguments: three points, of which zero vectors do not count, three unused numbers, and the index of a point. Index 0
// chooses one at random, and without points it is the position of the actor. The points are not moved together, so a
// zero vector before another point gives a wrong result.
void SpawnGenerator__GetSpawnPoint(ts_Actor* ts, int thread) {
    Vec3f points[3];
    CActor* self = ts->actorInfo.actor;
    int count = 0;
    Vec3f* p0 = (Vec3f*)ts_PopInt(ts, thread);
    Vec3f* p1 = (Vec3f*)ts_PopInt(ts, thread);
    Vec3f* p2 = (Vec3f*)ts_PopInt(ts, thread);
    ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    int index = ts_PopInt(ts, thread);
    if (p0->x + p0->y + p0->z != 0.0f) { points[0].Set(p0->x, p0->y, p0->z); count++; }
    if (p1->x + p1->y + p1->z != 0.0f) { points[1].Set(p1->x, p1->y, p1->z); count++; }
    if (p2->x + p2->y + p2->z != 0.0f) { points[2].Set(p2->x, p2->y, p2->z); count++; }
    Vec3f pos;
    float x, y, z;
    if (count <= 0) {
        pos = self->pos;
        x = pos.x; y = pos.y; z = pos.z;
    } else if (index > 0 && index < count) {
        int i = index % count;
        x = CopyX(points[i]);
        y = CopyY(points[i]);
        z = CopyZ(points[i]);
    } else {
        int i = Rand__RangeInt(&lbl_80405F88, 0, count - 1);
        x = CopyX(points[i]);
        y = CopyY(points[i]);
        z = CopyZ(points[i]);
    }
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, y);
    ts_PushFloat(ts, thread, z);
}

// Pushes a level velocity of 2 to 8 from the actor towards a point. The last three arguments are not used.
void SpawnGenerator__GetRandomVelocity(ts_Actor* ts, int thread) {
    Vec3f pos = ts->actorInfo.actor->pos;
    Vec3f* from = &pos;
    float x = ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    Vec3f to;
    ZeroVec(to);
    to.Set(x, from->y, z);
    Vec3f vel;
    ZeroVec(vel);
    vel = to - *from;
    NormFast(vel);
    vel = vel * RandRange(&lbl_80405F88, 2.0f, 8.0f);
    float velX = vel.x, velY = vel.y, velZ = vel.z;
    ts_PushFloat(ts, thread, velX);
    ts_PushFloat(ts, thread, velY);
    ts_PushFloat(ts, thread, velZ);
}

// The events of the check point carry the instance of the actor at which the avatar starts again.
void CheckPoint__SetDestination(ts_Actor* ts, int thread) {
    CTriggerBox* checkPoint = (CTriggerBox*)ts_PopActor(ts, thread, 0);
    checkPoint->eventData = (S32)PORT_ADDR(ts_PopActor(ts, thread, 0)->ts);
}

// Whether the level is one of the three board races.
void SandSnow__IsLevelSandOrSnow(ts_Actor* ts, int thread) {
    int level = gWorld->setup->level;
    int result = 0;
    if (level >= LEVEL_D_SNOW) result = level <= LEVEL_D_SNOWTRICK;
    ts_PushInt(ts, thread, result);
}
}

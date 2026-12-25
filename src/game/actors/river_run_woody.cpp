// CRiverRunWoody, a Woody that floats down the river next to the avatar: how it is steered, attacks, crashes and dies.
#define OWNS_800DFAA8
#include "math/plain_calls.h"
#include "game/functions.h"
#include "game/avatar.h"
#include "game/devices.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/path.h"
#include "game/query.h"
#include "game/script.h"
#include "game/world.h"

// Animations of a Woody.
enum {
    kWoodyAnimFloat = 0,
    kWoodyAnimAttackPlusX = 0x100,      // the avatar is on the side of its positive x axis
    kWoodyAnimAttackMinusX = 0x200,
    kWoodyAnimDie = 0x300
};

enum {
    EVENT_WOODY_HIT = 0xF,              // sent by CRiverRunWoody__AttackAll, the sender is the avatar
    EVENT_WOODY_DIED = 0xF8             // to the level script
};

extern "C" {
extern S32 lbl_80405F88;                // state of the random numbers

PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int group) asm("PathManager__FindPath");

void CRiverRunWoody__AttackPlusX(CRiverRunWoody* self);
void CRiverRunWoody__AttackMinusX(CRiverRunWoody* self);
void CRiverRunWoody__UpdateAttack(CRiverRunWoody* self, CAvatar* avatar, float distance);
void CRiverRunWoody__PushToAvatar(CRiverRunWoody* self, CAvatar* avatar, float distance, float dt);
void CRiverRunWoody__CheckTooFarBehind(CRiverRunWoody* self, F32* ahead, float avatarRiverDistance);
void CRiverRunWoody__PushFromAvatar(CRiverRunWoody* self, CAvatar* avatar, float distance, float dt);
CRiverRunWoody* CRiverRunWoody__FindNearestBuddy(CRiverRunWoody* self, F32* distanceSq, Vec3f* offset);
void CRiverRunWoody__PushFromBuddy(CRiverRunWoody* self, CRiverRunWoody* buddy, float distanceSq, float dt, Vec3f* offset);
void CRiverRunWoody__SetRiverDistance(CRiverRunWoody* self, float riverDistance);
float CRiverRunWoody__GetRiverDistance(CRiverRunWoody* self);
void CRiverRunWoody__Respawn(CRiverRunWoody* self);
void CRiverRunWoody__PlayEffect(CRiverRunWoody* self, char* name);
void CRiverRunWoody__Die(CRiverRunWoody* self);
void CRiverRunWoody__AttackAll(int attack);
void CRiverRunWoody__KillAll();
void CRiverRunWoody__MarkAllAsWeak();
int CRiverRunWoody__GetCount();
}

static inline CAvatar* NearestAvatar(Vec3f* point, F32* distance) { return (CAvatar*)CWorld__FindNearestPlayer(gWorld, point, distance); }

static inline bool IsRemoved(CActor* actor)
{
    bool removed = false;
    if (actor->dying && actor->holdCount <= 0) removed = true;
    return removed;
}

// By the transposed matrix: from world space to the space of the actor.
static inline Vec3f Unrotate(const Vec3f& v, const Mtx33& r)
{
    return Vec3f(v.x * r.m[0] + v.y * r.m[1] + v.z * r.m[2], v.x * r.m[3] + v.y * r.m[4] + v.z * r.m[5],
                 v.x * r.m[6] + v.y * r.m[7] + v.z * r.m[8]);
}

static inline const Mtx44& SurfaceOf(const FloatingBody& body) { return body.surface; }
static inline const Vec3f& PositionOf(const FloatingBody& body) { return body.position; }
static inline float SubmersionOf(const FloatingBody& body) { return body.submersion; }

// Adds a force in the space of the surface: tuned for steps of 1/30 s and spread over a step of dt seconds.
static inline void AddForce(FloatingBody& body, const Vec3f& force, float dt) { body.force += force * 0.03333f * (1.0f / dt); }

// Attacks the nearest avatar and keeps the distance to it and to the nearest other Woody, then moves the body.
void CRiverRunWoody::Protagonist_v26(F32 dt)
{
    if (!onRiver) return;
    if (!(Abs(dt) < 1e-7f)) {
        Vec3f at = CActor::pos;
        F32 distance;
        CAvatar* avatar = NearestAvatar(&at, &distance);
        if (avatar) {
            CRiverRunWoody__UpdateAttack(this, avatar, distance);
            F32 avatarRiverDistance;
            avatar->riverDistance->Get(&avatarRiverDistance);
            F32 ahead = CRiverRunWoody__GetRiverDistance(this) - avatarRiverDistance;
            CRiverRunWoody__CheckTooFarBehind(this, &ahead, avatarRiverDistance);
            CRiverRunWoody__PushToAvatar(this, avatar, distance, dt);
            CRiverRunWoody__PushFromAvatar(this, avatar, distance, dt);
        }
        F32 buddyDistanceSq;
        CRiverRunWoody* buddy = CRiverRunWoody__FindNearestBuddy(this, &buddyDistanceSq, &at);
        CRiverRunWoody__PushFromBuddy(this, buddy, buddyDistanceSq, dt, &at);
    }
    body.Step(dt);
}

static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find(&query)); }

static inline void SetSegment(RayShape& ray, const Vec3f& from, const Vec3f& to)
{
    ray.Start() = from;
    ray.Dir() = to - from;
}

// Keeps the Woody out of the level geometry: casts a line from one unit behind the body to the new position and lets the
// body react to a hit. Dies when the body is more than 20 units away from the water surface.
void CRiverRunWoody::Protagonist_v27(F32)
{
    if (!onRiver) return;
    if (!(Abs(SubmersionOf(body)) <= 20.0f)) {
        CRiverRunWoody__Die(this);
        return;
    }
    RayHit hit;
    CQueryLine query;
    Vec3f dir = Pos() - PositionOf(body);
    dir.Normalize();
    Vec3f from = body.position - dir;
    Vec3f to = CActor::pos;
    SetSegment(query.ray, from, to);
    query.includeMask = kLayer80000000;
    query.GetRay().SetMode(0x10);    // the value of kRayNearest, not loaded from the constant here
    SetY(hit.pos, -10000.0f);
    hit.surface = 0xff;
    // The line sees collision layer 2 instead of layer 0.
    CCollisionMgr__SetLayer(gCollision, 0, 0);
    CCollisionMgr__SetLayer(gCollision, 2, 1);
    int found = Cast(query, hit);
    CCollisionMgr__SetLayer(gCollision, 2, 0);
    CCollisionMgr__SetLayer(gCollision, 0, 1);
    if (found && !hit.actor) {
        float depth = (from - to).Length() - (from - hit.pos).Length();
        FloatingBody__Bounce(&body, &hit.pos, &hit.normal, depth);
    }
    ZeroVec(body.force);
}

void CRiverRunWoody__AttackPlusX(CRiverRunWoody* self)
{
    if (!self->deathStarted) CActor__StartAnimation(self, kWoodyAnimAttackPlusX, 1, 0, 0);
}

void CRiverRunWoody__AttackMinusX(CRiverRunWoody* self)
{
    if (!self->deathStarted) CActor__StartAnimation(self, kWoodyAnimAttackMinusX, 1, 0, 0);
}

// Attacks to the side of the avatar when it is near. The original compares the distance with a squared one.
void CRiverRunWoody__UpdateAttack(CRiverRunWoody* self, CAvatar* avatar, float distance)
{
    float range = self->tuning->attack_distance;
    if (distance >= range * range) return;
    Vec3f target = avatar->pos;
    Vec3f offset = target - self->Pos();
    Vec3f local = Unrotate(offset, self->Rot());
    if (!(local.x >= 0.0f)) CRiverRunWoody__AttackMinusX(self);
    else CRiverRunWoody__AttackPlusX(self);
}

// Pushes it towards an avatar that is too far away.
void CRiverRunWoody__PushToAvatar(CRiverRunWoody* self, CAvatar* avatar, float distance, float dt)
{
    if (distance <= self->tuning->min_distance_from_avatar) return;
    Vec3f dir = avatar->Pos() - self->Pos();
    SetY(dir, 0.0f);
    dir.Normalize();
    Vec3f local;
    Vec3f force = dir * self->tuning->to_tak_push_force;
    SurfaceOf(self->body).ToLocal(local, force);
    AddForce(self->body, local, dt);
}

// Puts it back near the avatar when it is too far behind; ahead: distance along the river.
void CRiverRunWoody__CheckTooFarBehind(CRiverRunWoody* self, F32* ahead, float)
{
    if (*ahead < -self->tuning->extreme_distance_from_avatar) CRiverRunWoody__Respawn(self);
}

// Pushes it away from an avatar that is too near.
void CRiverRunWoody__PushFromAvatar(CRiverRunWoody* self, CAvatar* avatar, float distance, float dt)
{
    if (distance >= self->tuning->min_distance_from_avatar) return;
    Vec3f dir = self->Pos() - avatar->Pos();
    dir.Normalize();
    Vec3f local;
    Vec3f force = dir * self->tuning->near_push_force;
    SurfaceOf(self->body).ToLocal(local, force);
    AddForce(self->body, local, dt);
}

// Nearest other Woody on the river; offset points from it to this one.
CRiverRunWoody* CRiverRunWoody__FindNearestBuddy(CRiverRunWoody* self, F32* distanceSq, Vec3f* offset)
{
    *distanceSq = kFloatMax;
    CRiverRunWoody* nearest = 0;
    for (int i = 0; i < lbl_803C6098.count; i++) {
        CRiverRunWoody* woody = lbl_803C6098[i];
        if (woody == self || !woody->onRiver) continue;
        Vec3f d = self->Pos() - woody->Pos();
        float l = LenSq(d);
        if (!(l >= *distanceSq)) {
            *distanceSq = l;
            nearest = lbl_803C6098[i];
            *offset = d;
        }
    }
    return nearest;
}

// Pushes it away from another Woody that is too near.
void CRiverRunWoody__PushFromBuddy(CRiverRunWoody* self, CRiverRunWoody* buddy, float distanceSq, float dt, Vec3f* offset)
{
    if (!buddy) return;
    if (distanceSq >= self->tuning->min_distance_between_buddies * self->tuning->min_distance_between_buddies) return;
    Vec3f dir = *offset;
    SetY(dir, 0.0f);
    dir.Normalize();
    Vec3f local;
    Vec3f force = dir * self->tuning->buddy_push_force;
    SurfaceOf(self->body).ToLocal(local, force);
    AddForce(self->body, local, dt);
}

// Puts it on the river, the path "ATiki", at a distance from its start.
void CRiverRunWoody__SetRiverDistance(CRiverRunWoody* self, float riverDistance)
{
    PathManager* paths = GetPathManager();
    if (!paths) return;
    Path* river = FindPath(paths, "ATiki", PathManager::kAllGroups);
    if (!river) return;
    self->CActor::pos = river->EvaluateAtDistance(riverDistance);
}

// Its distance from the start of the river, 0 without a river.
float CRiverRunWoody__GetRiverDistance(CRiverRunWoody* self)
{
    float distance = 0.0f;
    PathManager* paths = GetPathManager();
    if (paths) {
        Path* river = FindPath(paths, "ATiki", PathManager::kAllGroups);
        if (river) {
            Path__SetMeasureHeight(river, 1);
            distance = river->GetNearestDistance(self->CActor::pos);
        }
    }
    return distance;
}

void CRiverRunWoody::HandleEvent(int id, void* data, CActor* sender)
{
    int event = (U16)id;
    if (event == EVENT_WOODY_HIT) {
        Vec3f at = CActor::pos;
        F32 distance;
        if (sender != NearestAvatar(&at, &distance)) return;
        int roll = Rand__RangeInt(&lbl_80405F88, 0, 99);
        if (tuning->chance_to_die_when_hit_by_tak > roll) {
            if (!IsRemoved(this)) {
                CRiverRunWoody__PlayEffect(this, "RRWoody_DieHit");
                CRiverRunWoody__Die(this);
            }
        } else {
            CRiverRunWoody__PlayEffect(this, "RRWoody_Hit");
        }
    } else if (event == EVENT_GO) {
        CActor__StartAnimation(this, kWoodyAnimFloat, 1, 0, 0);
        onRiver = 1;
    } else {
        CSimple::HandleEvent(id, data, sender);
    }
}

// Puts it back on the river behind the nearest avatar.
void CRiverRunWoody__Respawn(CRiverRunWoody* self)
{
    CFighter__EnableWeapon(self, 0);
    Vec3f at = self->CActor::pos;
    F32 distance;
    CAvatar* avatar = NearestAvatar(&at, &distance);
    F32 riverDistance;
    avatar->riverDistance->Get(&riverDistance);
    CRiverRunWoody__SetRiverDistance(self, riverDistance - self->tuning->respawn_distance_from_avatar);
}

// Plays the sound and the particle effect `name` at its place and speaks the line `name`2.
void CRiverRunWoody__PlayEffect(CRiverRunWoody* self, char* name)
{
    if (!name) return;
    float full = 1.0f;
    Vec3f* at = &self->CActor::pos;
    Sound__Play3DWithSourceAndVolumePitch(name, at, full, 0.0f, 0);
    char line[100];
    strcpy(line, name);
    strcat(line, "2");
    AvatarVoice__Say((char*)&self->voice, line, 0, full);
    ParticleEffect__Spawn(name, at, 0, 0, 0, 0.0f, full, 0, full, full, 0, -1, 0, 0);
}

int CRiverRunWoody::Protagonist_v31(CActor* other, Contact* contact, int arg) { return body.Touch(other, contact, arg); }

// Crashed into something: it may die, at most one try in 0.25 s.
void CRiverRunWoody::Protagonist_v33(CActor*, Contact*)
{
    if (dieWanted && !IsRemoved(this)) {
        CRiverRunWoody__PlayEffect(this, "RRWoody_DieCrash");
        CRiverRunWoody__Die(this);
    }
    float now = gTime.prevTime;
    if (now - lastHitTime < 0.25f) return;
    lastHitTime = now;
    int roll = Rand__RangeInt(&lbl_80405F88, 0, 99);
    if (tuning->chance_to_die_when_colliding > roll && (OFF(U16, (ts_Actor*)ts, 0xAA) & 2)) {
        if (!IsRemoved(this)) {
            CRiverRunWoody__PlayEffect(this, "RRWoody_DieCrash");
            CRiverRunWoody__Die(this);
        }
    } else {
        CRiverRunWoody__PlayEffect(this, "RRWoody_Crash");
    }
}

// Starts its death, once.
void CRiverRunWoody__Die(CRiverRunWoody* self)
{
    if (!self->deathStarted) {
        CFighter__EnableWeapon(self, 0);
        CActor__StartAnimation(self, kWoodyAnimDie, 1, 0, 0);
        CEventDispatcher__Send((char*)&gEvents, EVENT_TO_LEVEL | EVENT_WOODY_DIED, 0, self, 0);
        self->deathStarted = 1;
    }
}

// An attack of the avatar: hits the Woodies around it. attack: only printed.
void CRiverRunWoody__AttackAll(int attack)
{
    for (int i = 0; i < lbl_803C6098.count; i++) {
        if (!lbl_803C6098[i]->onRiver) continue;
        Vec3f pos = lbl_803C6098[i]->CActor::pos;
        Vec3f at = pos;
        F32 distance;
        CAvatar* avatar = NearestAvatar(&at, &distance);
        at = avatar->pos;
        Vec3f offset = at - pos;
        float distanceSq = LenSq(offset);
        DebugPrintf("attack %d on woody at %f hits in %f\n", attack, sqrtf(distanceSq),
            lbl_803C6098[i]->tuning->tak_death_blossom_radius);
        if (distanceSq >= lbl_803C6098[i]->tuning->tak_death_blossom_radius * lbl_803C6098[i]->tuning->tak_death_blossom_radius) continue;
        Vec3f unused = at - pos;    // the original computes it again
        lbl_803C6098[i]->HandleEvent(EVENT_WOODY_HIT, 0, avatar);
    }
}

// Kills all Woodies on the river.
void CRiverRunWoody__KillAll()
{
    for (int i = 0; i < lbl_803C6098.count; i++) {
        CRiverRunWoody* woody = lbl_803C6098[i];
        if (woody->onRiver) CRiverRunWoody__Die(woody);
    }
}

// Lets all Woodies on the river die at their next crash.
void CRiverRunWoody__MarkAllAsWeak()
{
    for (int i = 0; i < lbl_803C6098.count; i++) {
        CRiverRunWoody* woody = lbl_803C6098[i];
        if (woody->onRiver) woody->dieWanted = 1;
    }
}

// Number of Woodies on the river.
int CRiverRunWoody__GetCount()
{
    int n = 0;
    for (int i = 0; i < lbl_803C6098.count; i++)
        if (lbl_803C6098[i]->onRiver) n++;
    return n;
}

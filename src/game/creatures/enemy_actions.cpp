// What the states of the enemies have in common: targets of a happy enemy, the ground below and ahead, wandering, flying, and the
// helpers of a spawner.
#define OWNS_800D34A0
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/offset.h"
#include "game/pickups.h"
#include "game/query.h"
#include "game/script.h"

extern "C" {
extern S32 lbl_80405F88;                // random seed
extern U32 lbl_80405708;                // event groups for the removal of an ignored actor

CEnemy* CreateActor(const char* type, const char* model, const char*, const char*, const Vec3f* pos, int visibilitySet, float yaw)
    asm("Simple__CreateFromType");
}

// Height above the ground, and the ground height, of an actor without ground below it.
#define NO_GROUND 10000000.0f

// CEnemy::state
enum {
    kEnemyIdle = 1,
    kEnemyDead = 5,
    kEnemyAtTower = 0x15
};

extern "C" {
// Leaves nine mini dream manas in a grid around the neck of an angler or a spider. The original adds the z axis of the bone to the
// position of the enemy, not the place of the bone.
void CEnemy__DropDreamMana(CEnemy* self)
{
    Vec3f base;
    if (self->kind == ENEMY_ANGLER) base = ((Bone*)CActor__GetBoneByName(self, "neck6"))->local.Fwd();
    else base = ((Bone*)CActor__GetBoneByName(self, "neck5"))->local.Fwd();
    float shiftX = RandRange(&lbl_80405F88, -3.0f, 3.0f);
    float shiftZ = RandRange(&lbl_80405F88, -3.0f, 3.0f);
    for (int i = -3; i <= 2; i += 2) {
        for (int j = -3; j <= 2; j += 2) {
            Vec3f at;
            ZeroVec(at);
            at.x = RandRange(&lbl_80405F88, -1.0f, 1.0f) + (float)i + shiftX;
            at.y = RandRange(&lbl_80405F88, -0.25f, 0.75f);
            at.z = RandRange(&lbl_80405F88, -1.0f, 1.0f) + (float)j + shiftZ;
            at = at + base;
            at = at + self->Pos();
            new CPickup(PICKUP_DREAM_MANA, at, self->visibilitySet);
        }
    }
}

// Makes the nearest hidden circuit gunk within alertDist the partner, unless another enemy of the group has it. Returns whether
// there is one.
int CEnemy__FindCircuitGunk(CEnemy* self)
{
    int found = 0;
    float best = 3.39e38f;
    for (ActorListNode* n = gActorMgr->nonProtagonists.head; n; n = n->next) {
        CSimple* gunk = (CSimple*)(CActor*)n->actor;
        if ((IsType(gunk, kClass_Exploder) || IsType(gunk, kClass_Simple)) && gunk->actorType == ACTOR_CIRCUITGUNK
            && (gunk->ts->flags & kInstanceHidden)) {
            Vec3f d = self->Pos() - gunk->Pos();
            if (LenSq(d) < best) {
                if (!self->group || !EnemyGroup__IsPartnerNameTaken((char*)(EnemyGroup*)self->group, self, gunk->ts->info->name)) {
                    best = LenSq(self->Pos() - gunk->Pos());
                    if (best < self->alertDistSq) {
                        self->partner = (CEnemy*)gunk;
                        Vec3f at(gunk->CActor::pos);
                        CEnemy__TurnToward(self, &at);
                        found = 1;
                    }
                }
            }
        }
    }
    return found;
}

// Makes the power tower that is nearest to the home of the enemy, and within alertDist, the partner. With enough hits of gunk on
// the tower the enemy goes to the point 10 above it; with a negative number it gives up its patrol. Returns whether there is a tower.
int CEnemy__FindPowerTower(CEnemy* self)
{
    int found = 0;
    self->partner = 0;
    float best = 3.39e38f;
    for (ActorListNode* n = gActorMgr->protagonists.head; n; n = n->next) {
        CSimple* tower = (CSimple*)(CActor*)n->actor;
        if (IsType(tower, kClass_Simple) && tower->actorType == ACTOR_POWERTOWER) {
            Vec3f d = self->home - tower->Pos();
            if (LenSq(d) < best) {
                best = LenSq(self->home - tower->CActor::pos);
                if (best < self->alertDistSq) {
                    self->partner = (CEnemy*)tower;
                    found = 1;
                    int hits = ts_GetVarInt(tower->ts, 3, "numGunkHit");
                    if (hits >= self->gunkHits) {
                        Vec3f up;
                        ZeroVec(up);
                        SetY(up, 10.0f);
                        Vec3f at(tower->CActor::pos + up);
                        CEnemy__TurnToward(self, &at);
                        CEnemy__SetState(self, kEnemyAtTower);
                    } else if (hits < 0) {
                        self->patrol = 0;
                        CEnemy__SetState(self, kEnemyIdle);
                    }
                }
            }
        }
    }
    return found;
}

CEnemy* CEnemy__GetPartner(CEnemy* self) { return self->partner; }

// Height of an actor above the ground, NO_GROUND if there is none.
float CActor__GetHeightAboveGround(CActor* self)
{
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.Ignore(self);
    query.excludeMask = kLayer02000000;
    Vec3f pos = self->pos;
    query.Above(pos, 1.0f);
    if (!gCollision->Find(&query)) return NO_GROUND;
    CQueryXZ& found = query;    // this and the two zeros only change the choice of registers
    float top = 0.0f;
    float height = 0.0f;
    top = pos.y;
    height = top - query.end.y;
    return height;
}

// Number of dream manas within a horizontal distance of an actor.
int CActor__CountDreamManaNear(CActor* self, float range)
{
    int count = 0;
    for (ActorListNode* n = gActorMgr->protagonists.Next(0); n; n = gActorMgr->protagonists.Next(n)) {
        CSimple* pickup = (CSimple*)(CActor*)n->actor;
        if (IsType(pickup, kClass_Pickup) && pickup->actorType == ACTOR_DREAM_MANA) {
            Vec3f d = self->Pos() - pickup->Pos();
            if (LenSqXZ(d) < range * range) count++;
        }
    }
    return count;
}

// Height of the ground below an actor, NO_GROUND if there is none.
float CActor__GetGroundHeight(CActor* self)
{
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.Ignore(self);
    query.excludeMask = kLayer02000000;
    Vec3f pos = self->pos;
    query.Above(pos, 1.0f);
    if (!gCollision->Find(&query)) return NO_GROUND;
    CQueryXZ& found = query;    // only for the register that holds the address of the query
    return query.end.y;
}
}

// CQueryLine of game/query.h, written out: CActor__IsWayBlocked copies the class id member by member, which orders its loads differently.
extern "C" {
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B70[];
}
struct LineQueryEntity {
    TypeId type;
    Flags category, includeMask, includeLacking, excludeMask, excludeLacking;
    S32 selectShape;
    CActor* ignoreActor;
    void* shape;
    char* vtable;

    LineQueryEntity(const TypeId& id)
    {
        vtable = CStageEntity__vtable;
        type.value = id.value;
        type.mask = id.mask;
        type.childMask = id.childMask;
        type.childShift = id.childShift;
        category = kLayerNone;
        includeMask = kLayerAll;
        includeLacking = kLayerNone;
        excludeMask = kLayerNone;
        excludeLacking = kLayerNone;
        selectShape = 1;
        ignoreActor = 0;
        shape = 0;
    }
};
struct LineQueryHead : LineQueryEntity {
    LineQueryHead(const TypeId& id) : LineQueryEntity(id) { vtable = CQuery__vtable; }
};
struct LineQueryBase : LineQueryHead {
    S32 ownShape;
    SingleShapeInterface single;
    IgnoreList* ignored;
    S32 ownsIgnored;
    PoolMark mark;

    LineQueryBase(const TypeId& id) : LineQueryHead(id)
    {
        category |= kLayer20000000;
        ignored = 0;
        ownsIgnored = 0;
        selectShape = 1;
        ignoreActor = 0;
        ownShape = 0;
    }
    void ApplyIgnored()
    {
        if (ignored == 0) {
            selectShape = 0;
            ignoreActor = 0;
            return;
        }
        int n = ignored->count;
        if (n > 1) {
            selectShape = 1;
        } else {
            selectShape = 0;
            if (n == 1) ignoreActor = ignored->data[0];
            else ignoreActor = 0;
        }
    }
};
struct LineQueryTyped : LineQueryBase {
    LineQueryTyped(const TypeId& id) : LineQueryBase(id) { vtable = lbl_80384B70; }
};
struct LineQuery : LineQueryTyped {
    RayShape ray;

    LineQuery(const TypeId& id = kClass_64000000[0]) : LineQueryTyped(id)
    {
        selectShape = 0;
        ownShape = 1;
        shape = &ray;
        single.SetShape(&ray);
        ApplyIgnored();
    }
    void Destroy(int flags) asm("CastQuery__dtor_a");    // the destructor of CQueryLine
    RayShape& GetRay() { return ray; }
};
SIZE_CHECK(LineQuery, 0x90);

static inline int Cast(LineQuery& query, RayHit& hit) { return hit.Fill(query.GetRay(), gCollision->Find((CStageEntity*)&query)); }
// The detour through Same only adds an inline level, which CActor__IsWayAheadBlocked needs.
static inline RayShape& Same(RayShape& ray) { return ray; }
static inline int Cast(CQueryLine& query, RayHit& hit) { return hit.Fill(Same(query.GetRay()), gCollision->Find(&query)); }

extern "C" {
// Whether an actor cannot go straight to a point: something is in the way 0.2 above its feet, or there is no ground within 1.5 at the
// end.
int CActor__IsWayBlocked(CActor* self, const Vec3f to)
{
    Vec3f start = self->pos;
    AddY(start, 0.2f);
    Vec3f end = to;
    end.y = Y(start) + 0.2f;
    Segment line;
    line.a = start;
    line.b = end;
    LineQuery query;
    query.GetRay().SetSegment(line.a, line.b);
    query.excludeMask = kLayer02000000.Plus(kLayer00000800);
    RayHit hit;
    if (Cast(query, hit)) {
        query.Destroy(2);
        return 1;
    }
    line.a = end;
    line.b.y -= 1.5f;
    query.GetRay().SetSegment(line.a, line.b);
    if (Cast(query, hit)) {
        query.Destroy(2);
        return 0;
    }
    query.Destroy(2);
    return 1;
}

// The same for the point at a distance in front of an actor.
int CActor__IsWayAheadBlocked(CActor* self, float distance)
{
    Vec3f end;
    Vec3f start;
    Segment line;
    CQueryLine query;
    RayHit hit;
    start = self->Pos();
    start.y += 0.2f;
    end.Set(0.0f, 0.0f, distance);
    end = end * self->Rot();
    end = end + self->Pos();
    SetY(end, self->Pos().y + 0.2f);
    line.a = start;
    line.b = end;
    query.GetRay().SetSegment(line.a, line.b);
    query.excludeMask = kLayer02000000.Plus(kLayer00000800).Plus(kLayer04000000);
    int found = Cast(query, hit);
    if (found) return 1;
    line.a = end;
    line.b.y -= 1.5f;
    query.GetRay().SetSegment(line.a, line.b);
    query.excludeMask = kLayer00000800.Plus(kLayer04000000);
    found = Cast(query, hit);
    return found ^ 1;
}

// Walks towards the start position. Nearer to it than maxDistance the direction is random, the more the nearer it is.
void CEnemy__Wander(CEnemy* self)
{
    Vec3f d = self->startPos - self->CActor::pos;
    {
        Vec3f to = self->startPos;
        CEnemy__TurnToward(self, &to);
    }
    float veer = 0.0f;
    if (d.Length() < self->maxDistance) {
        veer = (self->maxDistance - d.Length()) / self->maxDistance;
        veer = RandRange(&lbl_80405F88, -veer, veer) * lbl_80406F68;
    }
    self->turnOn = 0;
    self->wantedYaw = self->aimYaw + veer;
    self->unk_A34 = 0.1f;
    self->unk_A28 = 1;
    self->moveOn = 0;
    self->wantedSpeed = self->settingSpeed;
}

// Starts the clock of a flight.
void CEnemy__StartFlightClock(CEnemy* self)
{
    self->unk_7E4 = 1;
    OFF(F32, self, 0x7E8) = gTime.prevTime;
}

// Seconds since the start of the flight.
float CEnemy__GetFlightTime(CEnemy* self) { return gTime.prevTime - OFF(F32, self, 0x7E8); }

void CEnemy__Accelerate(CEnemy* self, float maxSpeed, float acceleration, float seconds)
{
    self->wantedSpeed += acceleration * seconds;
    if (self->wantedSpeed > maxSpeed) self->wantedSpeed = maxSpeed;
}

void CEnemy__Decelerate(CEnemy* self, float minSpeed, float deceleration, float seconds)
{
    self->wantedSpeed -= deceleration * seconds;
    if (self->wantedSpeed < minSpeed) self->wantedSpeed = minSpeed;
}

// The turning rate is `rate` at the speed `fullSpeed`, and in proportion to the speed otherwise.
void CEnemy__ScaleTurnRate(CEnemy* self, float rate, float fullSpeed) { self->unk_A34 = rate * (self->wantedSpeed / fullSpeed); }

// Rises to a height above the ground, and fades the two loop sounds in on the way. Returns whether it is there.
int CEnemy__RiseToHeight(CEnemy* self, float height)
{
    int done;
    Vec3f vel(0.0f, 0.0f, 0.0f);
    float level = CActor__GetHeightAboveGround(self);
    if (level > height) {
        Sound__SetHandleVolume((void*)self->loopSounds[0], 1.0f);
        Sound__SetHandleVolume((void*)self->loopSounds[1], 1.0f);
        self->vel = vel;
        self->gravity = -0.5f;
        done = 1;
    } else {
        level = height - level;
        level /= height;
        level = 1.0f - level;
        Sound__SetHandleVolume((void*)self->loopSounds[0], level);
        Sound__SetHandleVolume((void*)self->loopSounds[1], level);
        SetY(vel, 0.2f);
        self->gravity = 0.0f;
        self->vel = vel;
        done = 0;
    }
    return done;
}

// Removes the missiles that an actor has fired.
void CActor__RemoveMissiles(CActor* self)
{
    for (ActorListNode* n = gActorMgr->protagonists.head; n; n = n->next) {
        CMissile* missile = (CMissile*)(CActor*)n->actor;
        if (IsType(missile, kClass_Missile) && missile->owner == self) CActor__MarkForDeath(missile, 0.0f);
    }
}
}

// Ends the collision between an actor and `other`; with 0 it collides with everything again.
static inline void IgnoreForCollision(CSimple* actor, ActorInterface* other)
{
    actor->ignoreInterface = other;
    if (other) {
        actor->ignoreActor = other->ActorInterface_v05();
        CActor* ignored = actor->ignoreInterface->ActorInterface_v05();
        U32 events = lbl_80405708;
        actor->ignoredActor = ignored;
        if (events) ignored->deathEvents |= events;
    } else {
        actor->ignoreActor = 0;
        actor->ignoredActor = 0;
    }
}

// The helpers of a spawner; their number is in gunkHits.
struct HelperList {
    S32 count;
    S32 unk_4;
    GP(CEnemy) enemies[3];

    void Add(CEnemy* enemy) { enemies[count] = enemy; count++; }
};

extern "C" {
// A spawner makes a puffer at its place and is busy with the animation. It can make the next one after 4 seconds.
void CEnemy__SpawnHelper(CEnemy* self)
{
    CActor__StartAnimation(self, 0x700, 1, 0, 0);
    self->respawnTime = gTime.prevTime + 4.0f;
    CEnemy* helper = CreateActor("nightmarepuffer", "nightmarepuffer", "", "", &self->CActor::pos, -1, self->angles.y);
    if (helper) {
        IgnoreForCollision(self, helper);
        ActorInterface& interface = *self;
        IgnoreForCollision(helper, &interface);
        IgnoreForCollision(helper, (CSimple*)(CActor*)self->target);
        CActor__StartAnimation(helper, 0x400, 1, 0, 0);
        helper->unk_AC8 = 1;
        helper->deathEvents |= EVENT_TO_ACTORS;
        helper->health = 1.0f;
        ((HelperList*)&self->gunkHits)->Add(helper);
    }
    CEnemy__SetPhase(self, 1);
    self->busy = 1;
    self->busySince = gTime.prevTime;
}

// Takes the helpers that have died (last step of their state) off the list of a spawner.
void CEnemy__ForgetDeadHelpers(CEnemy* self)
{
    for (int i = 0; i < self->gunkHits; i++) {
        if (self->helpers[i]->state == kEnemyDead && self->helpers[i]->statePhase == 5) {
            for (int j = i; j < self->gunkHits; j++) {
                if (j == self->gunkHits - 1) self->helpers[j] = 0;
                else self->helpers[j] = self->helpers[j + 1];
            }
            self->gunkHits--;
            i--;
        }
    }
}

// Removes all helpers of a spawner.
void CEnemy__RemoveHelpers(CEnemy* self)
{
    for (int i = self->gunkHits - 1; i >= 0; i--) {
        if (self->helpers[i]) {
            CActor__MarkForDeath(self->helpers[i], 0.0f);
            self->helpers[i] = 0;
            self->gunkHits--;
        }
    }
}
}

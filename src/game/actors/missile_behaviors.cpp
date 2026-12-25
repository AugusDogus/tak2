// What missiles do besides flying straight: the onImpact and onThink callbacks of the weapon table (homing missiles, bolas,
// piranhas, dream mana balls, spawners), how a missile bounces off an enemy that blocks it, and how it ends.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/actor_types.h"
#include "game/avatar.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/floater.h"
#include "game/level.h"
#include "game/light.h"
#include "game/missile.h"
#include "game/model.h"
#include "game/pickups.h"
#include "game/script.h"
#include "game/weapons.h"
#include "game/world.h"
#include "game/inline/helpers.h"

SIZE_CHECK(GatherTargets, 0x28);

extern "C" {
extern S32 gRandomSeed;                // random seed

void SendEvent(CEventDispatcher* events, int id, void* data, CActor* sender, EventHandler* to) asm("CEventDispatcher__Send");
void SendEventTo(CEventDispatcher* events, int id, void* data, CActor* sender, CActor* to) asm("CEventDispatcher__SendTo");
CMissile* Weapon_Launch(WeaponDef* def, Mtx33* rot, Vec3f* start, Vec3f* vel, Vec3f* angVel, CActor* owner, Weapon* weapon,
                        Vec3f* target, int) asm("ProjectileWeaponDef__FireMissile");
CEnemy* CreateActor(const char* type, const char* model, const char*, const char*, Vec3f* pos, int visibilitySet, float yaw)
    asm("Simple__CreateFromType");

}

static inline float HalfAngle(float degrees) { return kDegToRad * degrees * 0.5f; }
// Heading and pitch of the flight.
static inline float FlightYaw(const CActor* self)
{
    const Vec3f* v = &self->vel;
    return Atan2(v->x, v->z);
}
static inline float FlightPitch(const CActor* self)
{
    const Vec3f* v = &self->vel;
    return Atan2(-v->y, sqrtf(v->x * v->x + v->z * v->z));
}
static inline float Pitch_MissileBehaviors(const Vec3f& v) { return Atan2(-v.y, sqrtf(v.x * v.x + v.z * v.z)); }
// Adds a force in the space of the missile.
static inline void PushLocal(CMissile* self, const Vec3f& f) { self->force += MulRows(f, self->axes); }

static inline void Transpose(Mat33& r)
{
    float a = r.m[0], b = r.m[1], c = r.m[2], d = r.m[3], e = r.m[4], f = r.m[5], g = r.m[6], h = r.m[7], i = r.m[8];
    r.m[0] = a; r.m[1] = d; r.m[2] = g;
    r.m[3] = b; r.m[4] = e; r.m[5] = h;
    r.m[6] = c; r.m[7] = f; r.m[8] = i;
}
// The place of the principal axes in the object.
static inline void SetFrame(CRigidBody* body, const Vec3f& center, const Mat33& axes)
{
    body->centerOffset = center;
    body->axes = axes;
}

static inline void RemoveLight(CMissile* self)
{
    if (self->trailLight) {
        LightMgr__RemoveDynamicLight(&gLightMgr, self->trailLight);
        if (self->trailLight) delete self->trailLight;
        self->trailLight = 0;
    }
}
// Prepares a new enemy and reports it to Tlaloc.
static inline void SendToTlaloc(CMissile* self, CEnemy* enemy)
{
    if (enemy) {
        enemy->health = 1.0f;
        enemy->deathEvents |= EVENT_TO_ACTORS;
        SendEventTo(&gEvents, EVENT_TO_ACTORS | 0x119, enemy, self, (CActor*)CActorMgr__FindSimpleByName("tlaloc"));
    }
}

#ifdef WHOLE_UNIT
extern "C" void NapalmBlob__Dropped(NapalmBlob* self, NapalmManager* mgr, const Vec3f* pos, const Vec3f* vel, int kind);

// The functions named Dropped are not in retail: its linker dropped what nothing calls, but kept the constants and strings. The code is a
// guess. These two are the impacts of a jar with water and of one with napalm, whose blobs fly off in all directions.
extern "C" void CMissile__Dropped1(CMissile* self, Vec3f* point, Vec3f*, CActor*)
{
    NapalmManager* napalm = gWorld->napalm;
    Sfx__Play3DAtPos("H2OJar_break", point, 0);
    Vec3f start = *point + Vec3f(0.0f, 1.0f, 0.0f) * 0.3f;
    for (int i = 0; i < 5; i++) {
        Vec3f vel = self->vel * 0.1f;
        vel.y += RandRange(&gRandomSeed, 1.5f, 2.5f);
        vel *= RandRange(&gRandomSeed, 2.0f, 3.0f);
        NapalmBlob__Dropped(napalm->blobs.pool.Alloc(), napalm, &start, &vel, kNapalmPuddle);
    }
}
extern "C" void CMissile__Dropped2(CMissile* self, Vec3f* point, Vec3f*, CActor*)
{
    NapalmManager* napalm = gWorld->napalm;
    Sfx__Play3DAtPos("napejar_break", point, 0);
    Vec3f start = *point + Vec3f(0.0f, 2.0f, 1.0f) * 0.4f;
    for (int i = 0; i < 5; i++) {
        Vec3f vel = self->vel * 0.2f;
        vel.y += 4.0f;
        vel *= RandRange(&gRandomSeed, 0.8f, 1.2f);
        NapalmBlob__Dropped(napalm->blobs.pool.Alloc(), napalm, &start, &vel, kNapalmFuel);
    }
}
#endif

// The triple shot of an enemy that was turned into a bomb (MERV): takes a weapon of type 0x25 and fires three missiles from
// pos at up to three enemies around it, the second and third at least 25 degrees away from the first. Shots without an enemy
// go 120 degrees from the first one, opposite to the two others, or, with no enemy at all, in three directions 120 degrees
// apart, turned by a random angle.
extern "C" void Merv__FireTripleShot(CAvatar* owner, Vec3f* pos, CActor* bomb)
{
    GatherTargets gather;
    Mat33 rot;
    Vec3f dir;
    Vec3f spin;
    Vec3f start;
    Vec3f aim;
    Vec3f v;
    int i;
    float yaw;
    gather.position = *pos;
    gather.range = 15.0f;
    gather.ignore = bomb;
    for (i = 0; i < 5; i++) gather.found[i] = 0;
    CEventDispatcher__SendToAll(&gEvents, EVENT_TO_ACTORS | 0xD1, &gather, 0);
    WeaponInventory* inventory = &owner->weapons.inventory;
    if (bomb) {
        for (i = 0; i < 5; i++) {
            if (gather.found[i] == bomb) gather.found[i] = 0;
        }
    }
    CActor* targets[3];
    Vec3f places[3];
    spin.x = 0.0f; spin.y = 0.0f; spin.z = 0.0f;
    rot.SetIdentity();
    WeaponInventory__Add(inventory, kWeaponMervShot);
    Weapon* weapon = WeaponInventory__Select(inventory, kWeaponMervShot);
    WeaponDef* def = weapon->def;
    for (i = 0; i < 3; i++) targets[i] = 0;
    float firstYaw;
    int n;
    for (i = 0, n = 0; i < 5 && n < 3; i++) {
        if (gather.found[i]) {
            if (n == 0) {
                targets[n++] = gather.found[i];
                v = gather.found[i]->Pos() - *pos;
                v.Normalize();
                firstYaw = Atan2(v.x, v.z);
                firstYaw = WrapPi(firstYaw) * kRadToDeg;
            } else if (n < 3) {
                v = gather.found[i]->Pos() - *pos;
                v.Normalize();
                yaw = Atan2(v.x, v.z);
                yaw = WrapPi(yaw) * kRadToDeg;
                if (__builtin_fabsf(yaw - firstYaw) > 25.0f) targets[n++] = gather.found[i];
            }
        }
    }
    int count = 0;
    for (i = 0; i < 3; i++) {
        if (targets[i]) {
            places[i] = targets[i]->pos;
            count++;
        }
    }
    if (count < 3) {
        if (count == 0) {
            yaw = RandRange(&gRandomSeed, 0.0f, 360.0f) * kDegToRad;
            for (i = 0; i < 3; i++) {
                v.Set(0.0f, 0.0f, 5.0f);
                rot.SetRotY((float)i * Rad(120.0f) + yaw);
                v = v * rot;
                v = v + *pos;
                v.y -= 0.25f;
                places[i] = v;
                targets[i] = owner;
            }
        } else if (count == 1) {
            v = targets[0]->Pos() - gather.position;
            NormFast(v);
            yaw = Atan2(v.x, v.z);
            for (i = 1; i < 3; i++) {
                v.Set(0.0f, 0.0f, 5.0f);
                rot.SetRotY((float)i * Rad(120.0f) + yaw);
                v = v * rot;
                v = v + *pos;
                v.y -= 0.25f;
                places[i] = v;
                targets[i] = owner;
            }
        } else if (count == 2) {
            v = targets[0]->Pos() - gather.position;
            NormFast(v);
            yaw = Atan2(v.x, v.z);
            v = targets[1]->Pos() - gather.position;
            NormFast(v);
            yaw += Atan2(v.x, v.z);
            yaw *= 0.5f;
            yaw += Rad(180.0f);
            v.Set(0.0f, 0.0f, 5.0f);
            rot.SetRotY(yaw);
            v = v * rot;
            v = v + *pos;
            v.y -= 0.25f;
            places[2] = v;
            targets[2] = owner;
        }
    }
    rot.SetIdentity();
    for (i = 0; i < 3; i++) {
        if (targets[i]) {
            aim = places[i];
            aim.y += 0.33f;
            dir = aim - gather.position;
            NormFast(dir);
            start = *pos + dir * 0.5f;
            start.y = pos->y;
            dir = dir * 10.0f;
            Weapon_Launch(def, &rot, &start, &dir, &spin, owner, weapon, 0, 0);
        }
    }
}

// onImpact of darts and fireballs: removes the light.
extern "C" void CMissile__ImpactRemoveLight(CMissile* self, Vec3f*, Vec3f*, CActor*)
{
    RemoveLight(self);
}

// onImpact of the fireballs whose owner hears of a miss: removes the light, and sends event 0x13C if no actor was hit.
extern "C" void CMissile__ImpactReportMiss(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    RemoveLight(self);
    if (hit == 0) SendEventTo(&gEvents, EVENT_TO_AVATARS | EVENT_TO_ACTORS | 0x13C, 0, self, self->owner);
}

// onImpact of dream mana: one type gives 100 juju to an avatar that it hits, the other becomes a dream mana pickup, the
// carried one if there is one.
extern "C" void CMissile__ImpactDreamMana(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    int type = self->weapon->def->type;
    if (type == kWeaponDreamManaGift) {
        if (hit && IsType(hit, kClass_Avatar)) AvatarInventory__AddJuju(((CAvatar*)hit)->inventory, 1, 100.0f);
    } else if (type == kWeaponDreamMana && !self->dead) {
        CPickup* pickup = self->carried;
        if (!pickup) {
            CPickup__SetStationary(new CPickup(PICKUP_DREAM_MANA, *point, -2), 1);
        } else {
            CFloater__SetPosition(pickup, point);
            CPickup__SetStationary(pickup, 1);
            pickup->Hide(0);
        }
    }
    self->carried = 0;
    CMissile__Remove(self);
}

// onImpact: a nightmare imp appears.
extern "C" void CMissile__ImpactSpawnImp(CMissile* self, Vec3f* point, Vec3f*, CActor*)
{
    SendToTlaloc(self, CreateActor("nightmareimp", "nightmareimp", "", "", point, -1, 0.0f));
    CMissile__Remove(self);
}

// onImpact: a nightmare stalker appears.
extern "C" void CMissile__ImpactSpawnStalker(CMissile* self, Vec3f* point, Vec3f*, CActor*)
{
    SendToTlaloc(self, CreateActor("nightmarestalker", "nightmarestalker", "", "", point, -1, 0.0f));
    CMissile__Remove(self);
}

// An avatar blocks an acorn: it throws one back at the owner of the missile.
extern "C" void CMissile__ThrowBackAcorn(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    Vec3f start = self->pos;
    Mat33 rot;
    Vec3f dir;
    Vec3f spin;
    if (!IsType(hit, kClass_Avatar)) return;
    WeaponInventory* inventory = &((CAvatar*)hit)->weapons.inventory;
    WeaponInventory__Add(inventory, kWeaponReturnedAcorn);
    Weapon* weapon = WeaponInventory__Select(inventory, kWeaponReturnedAcorn);
    WeaponDef* def = weapon->def;
    Vec3f aim = self->owner->pos;
    aim.y += 0.6f;
    dir = aim - *point;
    NormFast(dir);
    dir = dir * 25.0f;
    rot.SetIdentity();
    spin.x = 0.0f; spin.y = 0.0f; spin.z = 0.0f;
    Weapon_Launch(def, &rot, &start, &dir, &spin, hit, weapon, 0, 0);
}

// Sets Weapon::deflected if the actor blocks the missile: a tikimen warrior blocks bolas and MERV shots from the front, a
// nightmare octopus blocks everything.
extern "C" void CMissile__TestBlocked(CMissile* self, Vec3f* point, CActor* hit)
{
    if (!hit || !IsType(hit, kClass_Fighter)) return;
    int type = self->weapon->def->type;
    if (((CFighter*)hit)->actorType == ACTOR_TIKIMENWARRIOR) {
        switch (type) {
        case kWeaponBola:
        case kWeaponMervShot:
        case kWeaponBindBola:
        case kWeaponMervBola: {
            Vec3f fwd;
            Vec3f dir;
            dir = -self->vel;
            dir.Normalize();
            fwd = Unit(hit->rot.Row(2));
            if (Dot(fwd, dir) > 0.0f) self->weapon->deflected = 1;
            break;
        }
        }
    } else if (((CFighter*)hit)->actorType == ACTOR_NIGHTMAREOCTOPUS)
        self->weapon->deflected = 1;
}

// Bounces the missile off the actor that blocked it, at speed 10: mirrored at the direction the actor faces, or up if it
// came from behind. It lives for another half second. The normal of the impact is not used, and neither is the direction
// to the owner that is computed for the second case.
extern "C" void CMissile__BounceOff(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    Vec3f dir;
    Vec3f facing(*normal);
    Vec3f& vel = self->vel;
    dir = Vec3f(-vel.x, -vel.y, -vel.z);
    dir.Normalize();
    facing = Unit(hit->rot.Row(2));
    float dot = Dot(dir, facing);
    if (dot >= 0.0f) {
        dir = facing * (dot + dot) - dir;
        dir *= 10.0f;
    } else {
        dir = self->owner->pos - hit->pos;
        dir.Normalize();
        ZeroVec(dir);
        SetY(dir, RandRange(&gRandomSeed, 0.3f, 1.0f));
        dir *= 10.0f;
    }
    self->vel = dir;
    self->ignoreActor = hit;
    self->impactPending = 0;
    self->weapon->deflected = 0;
    self->startTime = self->endTime = gTime.time;
    self->stopSpin = 1;
    self->skipImpact = 0;
    self->endTime += 0.5f;
    self->OnMoved();
    self->UpdateInstanceMatrix();
}

// onImpact of the tether bolas: ties the avatar that threw them to what they hit, if that can be tied. The point that is
// computed at the end is not used.
extern "C" void CMissile__ImpactTether(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    CAvatar* avatar = (CAvatar*)self->owner;
    CAvatar__HideTether(avatar);
    if (hit && AvatarWeapons__CanTether(&avatar->weapons, hit)) {
        avatar->tetherTarget = hit;
        SendEvent(&gEvents, EVENT_TO_AVATARS | 0xCC, hit, self, 0);
        Vec3f ahead = avatar->pos;
        MathUtil__OffsetPointXZByAngle(avatar->yaw * kRadToDeg, 2.0f, &avatar->pos, &ahead);
    }
}

#ifdef WHOLE_UNIT
// Particles around the point of the impact.
extern "C" void CMissile__Dropped3(CMissile* self, Vec3f* point, Vec3f* normal, CActor*)
{
    MissileDef* def = self->def;
    ParticleEffect__Spawn(def->hitEffect, point, normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
    Vec3f start = *point + *normal * 0.1f;
    start.x += RandRange(&gRandomSeed, -0.25f, 0.25f);
    start.z += RandRange(&gRandomSeed, -0.25f, 0.25f);
    start.y += 0.6f;
    ParticleEffect__Spawn(def->puffEffect, &start, normal, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
}
#endif

// The missile becomes the pickup that it looks like, the carried one if there is one.
extern "C" void CMissile__BecomePickup(CMissile* self, Vec3f* point, Vec3f*, CActor*)
{
    if (self->dead) return;
    CPickup* pickup = self->carried;
    if (!pickup) {
        CPickup__SetStationary(new CPickup(self->ts->info->name, *point), 0);
    } else {
        CFloater__SetPosition(pickup, point);
        CPickup__SetStationary(pickup, 0);
        pickup->Hide(0);
    }
    self->carried = 0;
    CMissile__Remove(self);
}

// onThink of homing missiles, from 0.3 seconds after the launch. If the first player controls the cannon, the target is a
// random Pinz or Needlz, or else the second player; all other missiles follow the first player. Only in the Dream Fortress
// they also move up and down, at half the force.
extern "C" void CMissile__ThinkHoming(CMissile* self, F32*)
{
    if (self->dead) return;
    if (self->startTime + 0.3f > gTime.time) return;
    if (!self->target) {
        if ((CActor*)ts_GetVarInt(self->owner->ts, TS_THREAD_AI, "controlActor") == gWorld->GetPlayer(0)) {
            CActor* found[2];   // not checked: a third one would be written behind it
            int n = 0;
            for (ActorListNode* node = gActorMgr->nonProtagonists.head; node; node = gActorMgr->nonProtagonists.Next(node)) {
                CActor* actor = node->actor;
                if (IsType(actor, kClass_Fighter) &&
                    (((CFighter*)actor)->actorType == ACTOR_PINZ || ((CFighter*)actor)->actorType == ACTOR_NEEDLZ))
                    found[n++] = actor;
            }
            if (n > 0) self->target = found[Random__IntBelow(n)];
            else self->target = gWorld->GetPlayer(1);
        } else {
            self->target = gWorld->GetPlayer(0);
        }
    }
    if (self->target) {
        float push = 50.0f, damp = -25.0f;
        if (gWorld->GetLevel() == LEVEL_DRMFORT) {
            push *= 0.5f;
            damp *= 0.5f;
        }
        Vec3f d;
        if (IsType(self->target, kClass_Simple)) d = Center((CSimple*)self->target) - self->Pos();
        else d = self->target->Pos() - self->Pos();
        Vec3f f = Unit(d) * push;
        if (gWorld->GetLevel() != LEVEL_DRMFORT) SetY(f, 0.0f);
        f = MulRows(f, self->Rot());
        PushLocal(self, f);
        Vec3f v = self->vel;
        Vec3f drag = Unit(v) * damp;
        drag = MulRows(drag, self->Rot());
        PushLocal(self, drag);
    }
    if (self->trailLight) self->trailLight->pos = self->pos;
}

// onThink of bolas: looks for the nearest target within 20 units, 15 degrees to each side and 10 degrees up and down, and
// flies to it from 0.15 seconds after the launch. Enemies answer event 0xE2 if they can be caught.
extern "C" void CMissile__ThinkBolas(CMissile* self, F32*)
{
    TargetSearch search;
    if (self->dead) return;
    if (!self->target) {
        search.headingCone = HalfAngle(30.0f);
        search.pitchCone = HalfAngle(20.0f);
        search.position = self->pos;
        float range = 20.0f;
        search.target = self->target;
        search.range = range;
        search.bestDistanceSq = range * range;
        search.keepDistanceSq = range * range;
        search.keepTarget = (S32)PORT_ADDR(self->target);
        search.heading = FlightYaw(self);
        search.pitch = FlightPitch(self);
        for (ActorListNode* node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
            CActor* actor = node->actor;
            if (IsType(actor, kClass_Enemy)) {
                SendEventTo(&gEvents, EVENT_TO_ACTORS | 0xE2, &search, self, actor);
            } else if (IsType(actor, kClass_Fighter) || IsType(actor, kClass_Exploder)) {
                TargetSearch__Consider(&search, actor);
            } else if (IsType(actor, kClass_Simple)) {
                switch (((CSimple*)actor)->actorType) {
                case ACTOR_TENTICLE:
                case ACTOR_TENTICLE_CANNON:
                case ACTOR_GRAPNEL_POLE:
                case ACTOR_POWERSWITCH:
                    TargetSearch__Consider(&search, actor);
                    break;
                }
            }
        }
        if (search.target) self->target = search.target;
    }
    if (self->startTime + 0.15f > gTime.time) return;
    if (!self->target) return;
    if (!CMissile__IsTargetAlive(self)) {
        self->target = 0;
        return;
    }
    CActor* target = self->target;
    if (!target) return;
    const float push = 50.0f, damp = -25.0f;
    float dy = (target->Pos().y - self->Pos().y) + target->ts->radius * 0.5f;
    Vec3f d(target->Pos().x - self->Pos().x, dy, target->Pos().z - self->Pos().z);
    Vec3f f = Unit(d) * push;
    f = MulRows(f, self->Rot());
    PushLocal(self, f);
    Vec3f v = self->vel;
    Vec3f drag = Unit(v) * damp;
    drag = MulRows(drag, self->Rot());
    PushLocal(self, drag);
}

// onThink of missile type 0x62: drifts to its target without changing its height.
extern "C" void CMissile__ThinkDriftToTarget(CMissile* self, F32*)
{
    if (!self->target) return;
    if (!CMissile__IsTargetAlive(self)) {
        self->target = 0;
        return;
    }
    const float push = 10.0f, damp = -5.0f;
    Vec3f d = self->target->Pos() - self->Pos();
    SetY(d, 0.0f);
    d.Normalize();
    Vec3f f = d * push;
    f = MulRows(f, self->Rot());
    PushLocal(self, f);
    Vec3f v = self->vel;
    Vec3f drag = Unit(v) * damp;
    SetY(drag, 0.0f);
    drag = MulRows(drag, self->Rot());
    PushLocal(self, drag);
}

// Makes the actor the target of the search if it is in the cone and nearer than the best one so far. With keepTarget an
// enemy of a higher rank replaces the present target at any distance up to keepDistanceSq, one of a lower rank never does.
extern "C" void TargetSearch__Consider(TargetSearch* search, CActor* actor)
{
    Vec3f d = actor->Pos() - search->position;
    float distanceSq = LenSq(d);
    float best = search->bestDistanceSq;
    if (search->keepTarget && search->target) {
        if (CEnemy__IsBetterTarget((CEnemy*)actor, (CEnemy*)(CActor*)search->target)) best = search->keepDistanceSq;
        else if (CEnemy__IsBetterTarget((CEnemy*)(CActor*)search->target, (CEnemy*)actor)) return;
        else best = search->bestDistanceSq;
    }
    if (!(distanceSq < best)) return;
    float yaw = WrapPi(search->heading - Yaw(d));
    if (!(__builtin_fabsf(yaw) < search->headingCone)) return;
    float pitch = WrapPi(search->pitch - Pitch_MissileBehaviors(d));
    if (!(__builtin_fabsf(pitch) < search->pitchCone)) return;
    search->target = actor;
    search->bestDistanceSq = distanceSq;
}

// onThink of missile type 0x56: stays 4 units in front of its owner and sends event 0x12F to the enemies.
extern "C" void CMissile__ThinkHoverBeforeOwner(CMissile* self, F32*)
{
    float push = 50.0f, damp = -40.0f;
    Vec3f offset(0.0f, 0.0f, 4.0f);
    SetY(offset, 1.0f);
    offset = offset * self->owner->Rot();
    Vec3f d = self->owner->Pos() + offset;
    d = d - self->Pos();
    d.Normalize();
    Vec3f f = d * push;
    f = MulRows(f, self->Rot());
    PushLocal(self, f);
    Vec3f v = self->vel;
    v.Normalize();
    Vec3f drag = v * damp;
    drag = MulRows(drag, self->Rot());
    PushLocal(self, drag);
    CMissile__AlertEnemiesAhead(self);
}

// onThink of a piranha. For 0.75 seconds it is pushed in the direction of the launch. Then it hunts its prey and bites it once a
// second when it is within 2 units; without a living prey it looks for one and swarms above its owner, to another point
// every quarter second. The model is turned to the flight direction.
extern "C" void CMissile__ThinkPiranha(CMissile* self, F32*)
{
    Clock* clock = &gTime;
    self->wanderTime += clock->dt;
    if (self->startTime + 0.75f > clock->time) {
        self->AddForce(self->wanderDirection, self->state.center);
        return;
    }
    CFighter* prey = (CFighter*)self->target;
    float push = 100.0f, brake = -50.0f;
    float lift;
    Vec3f d;
    if (prey && !prey->IsDead()) {
        lift = self->target->ts->radius * 0.5f;
        d = self->target->pos - self->pos;
        if (LenSq(d) < 4.0f && self->wanderTime > 1.0f) {
            prey->OnPiranhaBite();
            self->wanderTime = 0.0f;
        }
    } else {
        if (prey) CFighter__RemoveChaser(prey);
        CMissile__FindPrey(self);
        push = 50.0f;
        brake = -25.0f;
        lift = 3.0f;
        d = self->owner->pos - self->pos;
        if (self->wanderTime > 0.25f) {
            Vec3f r;
            r.x = 0.0f; r.y = 0.0f; r.z = 0.0f;
            r.x = RandRange(&gRandomSeed, -7.5f, 7.5f);
            r.y = RandRange(&gRandomSeed, -2.0f, 0.0f);
            r.z = RandRange(&gRandomSeed, -1.0f, 5.0f);
            r = r * self->owner->rot;
            d += r;
            self->wanderDirection = d;
            self->wanderTime = 0.0f;
        } else {
            d = self->wanderDirection;
        }
    }
    Vec3f v = self->vel;
    if (Normalize(v)) {
        Mat33 look;
        Matrix3__FromUnitDirection(&look, &v, 2, 1, 1);
        Mat33 toBody = self->state.orient;
        toBody.Invert();
        Mat33 axes = look * toBody;
        Transpose(axes);
        look = axes;
        SetFrame(self, self->centerOffset, look);
        CRigidBody__ActorFromState(self);
    }
    AddY(d, lift);
    Normalize(d);
    Vec3f f = d * push;
    self->AddForce(f, self->state.center);
    Vec3f back = self->vel;
    Normalize(back);
    Vec3f drag = back * brake;
    self->AddForce(drag, self->state.center);
}

#ifdef WHOLE_UNIT
// The living fighter that is nearest to the missile, 0 if it is closer than 1.
extern "C" CActor* CMissile__Dropped4(CMissile* self)
{
    float nearest = 3.39e38f;
    CActor* found = 0;
    for (ActorListNode* node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
        CActor* actor = node->actor;
        if (!IsType(actor, kClass_Fighter) || IsDead(actor)) continue;
        float distance = LenSq(actor->Pos() - self->Pos());
        if (distance < nearest) {
            nearest = distance;
            found = actor;
        }
    }
    return nearest < 1.0f ? 0 : found;
}
#endif

// onThink of darts and fireballs: the light follows.
extern "C" void CMissile__ThinkMoveLight(CMissile* self, F32*)
{
    if (self->trailLight) self->trailLight->pos = self->pos;
}

// Whether the target is still on the stage and not about to be deleted.
extern "C" int CMissile__IsTargetAlive(CMissile* self)
{
    if (!self->target) return 0;
    for (ActorListNode* node = gActorMgr->protagonists.head; node; node = gActorMgr->protagonists.Next(node)) {
        if (node->actor == self->target && !IsDead(node->actor)) return 1;
    }
    return 0;
}

// Ends the flying sound.
extern "C" void CMissile__StopFlySound(CMissile* self)
{
    if (self->sound) {
        if (Sound__IsHandlePlaying(self->sound)) SfxLoop__Stop(&self->sound);
        Sound__ReleaseHandle(&self->sound);
        self->sound = 0;
    }
}

// The missile hit something, or its time is over. A blocked missile may go on, see CMissile__Deflect; otherwise it shows its
// effect, tells a carried pickup and its holder with event 0x50, calls onImpact and is removed.
extern "C" void CMissile__Impact(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit)
{
    int type = self->weapon->def->type;
    CMissile__StopFlySound(self);
    CMissile__TestBlocked(self, point, hit);
    MissileDef* def = self->def;
    if (*def->hitEffect) {
        int deflected = self->weapon->deflected;
        if (!deflected && (!def->blockEffect || !*def->blockEffect))
            ParticleEffect__Spawn(def->hitEffect, &self->pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, (ParticlePlanes*)deflected, (Path*)deflected);
    }
    if (self->weapon->deflected == 1 && CMissile__Deflect(self, point, normal, hit, type)) return;
    CActor__Place(self, &self->pos, &self->rot);
    Actor__PlaySound3D(self, PORT_ADDR(self->def->hitSound), 1.0f);
    if (self->carried) {
        SendEvent(&gEvents, 0x50, 0, self, self->carried);
        CPickup* pickup = self->carried;
        if (pickup->holder) SendEventTo(&gEvents, 0x50, 0, pickup, pickup->holder);
    }
    if (self->def->onImpact && !self->skipImpact) self->def->onImpact(self, point, normal, hit);
    CMissile__Remove(self);
}

// Hides and removes the missile, and the carried pickup unless that is being removed already.
extern "C" void CMissile__Remove(CMissile* self)
{
    if (self->dead) return;
    self->dead = 1;
    self->Hide(1);
    CActor__MarkForDeath(self, 0.0f);
    if (self->carried) {
        if (!IsDead(self->carried) && self->carried->deathDelay == 0.0f) CActor__MarkForDeath(self->carried, 0.0f);
        self->carried = 0;
    }
    self->includeMask = kLayerNone;
    CMissile__StopFlySound(self);
}

// What a blocked missile does, 1 if it goes on. Acorns are thrown back by an avatar, bolas and MERV shots bounce, everything
// else flies back to its owner at speed 8.5 and belongs to the actor that blocked it.
extern "C" int CMissile__Deflect(CMissile* self, Vec3f* point, Vec3f* normal, CActor* hit, int type)
{
    if (!hit) return 0;
    switch (type) {
    case kWeaponAcorn:
        CMissile__ThrowBackAcorn(self, point, normal, hit);
        self->weapon->deflected = 0;
        return 0;
    case kWeaponBola:
    case kWeaponMervShot:
    case kWeaponBindBola:
    case kWeaponMervBola:
        CMissile__BounceOff(self, point, normal, hit);
        self->weapon->deflected = 0;
        return 1;
    }
    Vec3f dir;
    Mtx33 unused;       // not used, and neither is the heading that Yaw computes
    dir = self->owner->pos - hit->pos;
    Yaw(dir);
    dir.Normalize();
    self->vel = dir = dir * 8.5f;
    self->owner = hit;
    self->impactPending = 0;
    self->ignoreActor = hit;
    self->weapon->deflected = 0;
    self->startTime = gTime.time;
    self->endTime = self->startTime + self->def->life + 2.0f;
    self->path.active = 0;
    self->OnMoved();
    self->UpdateInstanceMatrix();
    return 1;
}

// A piranha of an avatar looks for prey: event 0x12E asks the enemies within 20 units, 135 degrees to each side.
extern "C" void CMissile__FindPrey(CMissile* self)
{
    if (!IsType(self->owner, kClass_Avatar)) return;
    TargetSearch search;
    search.headingCone = HalfAngle(270.0f);
    search.pitchCone = HalfAngle(20.0f);
    search.position = self->pos;
    float range = 20.0f;
    search.target = 0;
    search.range = range;
    search.bestDistanceSq = range * range;
    search.keepDistanceSq = range * range;
    search.keepTarget = 0;
    search.heading = FlightYaw(self);
    search.pitch = FlightPitch(self);
    SendEvent(&gEvents, EVENT_TO_ACTORS | 0x12E, &search, self, 0);
    self->target = search.target;
}

// onImpact of a piranha: it lets go of its prey.
extern "C" void CMissile__ImpactPiranha(CMissile* self, Vec3f*, Vec3f*, CActor*)
{
    if (self->target) CFighter__RemoveChaser((CFighter*)self->target);
}

// Sends event 0x12F to the enemies: those closer to the missile than half its distance to the avatar react to it.
extern "C" void CMissile__AlertEnemiesAhead(CMissile* self)
{
    CActor* owner = self->owner;
    if (!IsType(owner, kClass_Avatar)) return;
    TargetSearch search;
    float range = (owner->pos - self->Pos()).Length() * 0.25f;
    range = range + range;
    search.position = self->pos;
    search.target = 0;
    search.range = range;
    search.bestDistanceSq = range * range;
    search.keepDistanceSq = range * range;
    search.keepTarget = 0;
    search.heading = FlightYaw(self);
    search.pitch = FlightPitch(self);
    search.headingCone = HalfAngle(90.0f);
    search.pitchCone = HalfAngle(20.0f);
    SendEvent(&gEvents, EVENT_TO_ACTORS | 0x12F, &search, self, 0);
}

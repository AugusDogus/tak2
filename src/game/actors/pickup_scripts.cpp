// Script natives of the pickups: creating, launching, hiding and removing them.
// "Arguments" gives them in the order in which they are popped, the last one of the call first.
#include "game/functions.h"
#include "game/actor.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/pickups.h"
#include "game/script.h"

extern "C" {
// Launches a feather, of a kind that depends on the health of the first player, from the point where a weapon hit the actor.
// The argument is the data of the hit event. The feather starts one unit from the point towards the actor that was hit and
// disappears after 10 seconds.
void Pickup__SpawnFeatherFromWeaponHit(ts_Actor* ts, int thread) {
    CSimple* self = (CSimple*)ts->actorInfo.actor;
    WeaponHitEvent* hit = (WeaponHitEvent*)ts_PopInt(ts, thread);
    Vec3f dir, start, point, normal, hitVel;
    Weapon* weapon;
    S32* result;
    Model* model;
    CSimple* actor;
    Simple__GetWeaponHitInfo(hit, &weapon, &result, &actor, &point, &normal, &hitVel, &model);
    dir = actor->pos - point;
    dir.Normalize();
    Vec3f& vel = dir;
    start = point + vel;
    vel = vel + vel;
    vel.y = 5.0f;
    dir.x = RandRange(&gRandom.seed, -1.0f, 1.0f);
    vel.z = RandRange(&gRandom.seed, -1.0f, 1.0f);
    Pickup__SpawnFeather(start, vel, self->visibilitySet, -1, 10.0f);
}

// Replaces the emitter of the pickup by the named one.
void Pickup__OverrideEmitter(ts_Actor* ts, int thread) {
    CActor* self = ts->actorInfo.actor;
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CPickup__SetEmitter((CPickup*)self, name);
    if (owned && name) delete[] name;
}

// Arguments: x, y, z, type name, whether the actor of the script is told about it (CPickup::holder), whether it is
// stationary, life in seconds or 0. Pushes the pickup.
void Pickup__Create(ts_Actor* ts, int thread) {
    Vec3f point;
    Vec3f& pos = point;
    pos.x = ts_PopFloat(ts, thread);
    pos.y = ts_PopFloat(ts, thread);
    pos.z = ts_PopFloat(ts, thread);
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    int held = ts_PopInt(ts, thread);
    int stationary = ts_PopInt(ts, thread);
    float life = ts_PopFloat(ts, thread);
    CPickup* pickup = new CPickup(name, pos);
    if (pickup) {
        CPickup__SetStationary(pickup, stationary ? 1 : 0);
        pickup->PostSetup();
        Flags layers(0x04000012);
        pickup->collisionLayers = kLayer1FBFFFFF.Plus(kLayer00400000).Only(layers);
        CSimple__UpdateCollisionMask(pickup);
        if (held) pickup->holder = ts->actorInfo.actor;
        if (life > 0.0f) CPickup__SetDeathTimer(pickup, life);
    }
    if (owned && name) delete[] name;
    ts_PushInt(ts, thread, (int)pickup);
}

void Pickup__SetMagnetDelay(ts_Actor* ts, int thread) {
    CPickup* pickup = (CPickup*)ts_PopActor(ts, thread, 1);
    float delay = ts_PopFloat(ts, thread);
    if (pickup) pickup->magnetDelay = delay;
}

void Pickup__Destroy(ts_Actor* ts, int thread) {
    CActor* pickup = ts_PopActor(ts, thread, 1);
    if (pickup) {
        CPickup__NotifyTaken((CPickup*)pickup);
        CActor__MarkForDeath(pickup, 0.0f);
    }
}

void Pickup__DisableBlowUp(ts_Actor* ts, int thread) {
    CPickup* self = (CPickup*)ts->actorInfo.actor;
    if (self) self->breakable = 0;
}

// Without effect: CPickup__SpawnedByJar is empty.
void Pickup__SpawnedByJar(ts_Actor* ts, int thread) {
    CActor* pickup = ts_PopActor(ts, thread, 1);
    if (pickup) CPickup__SpawnedByJar((CPickup*)pickup);
}

void Pickup__Enable(ts_Actor* ts, int thread) {
    CActor* pickup = ts_PopActor(ts, thread, 0);
    if (pickup) CPickup__Enable((CPickup*)pickup);
}

// Arguments: pickup, alpha that it is still drawn with, 0 to hide it completely.
void Pickup__Disable(ts_Actor* ts, int thread) {
    CActor* pickup = ts_PopActor(ts, thread, 0);
    float alpha = ts_PopFloat(ts, thread);
    if (pickup) CPickup__Disable((CPickup*)pickup, alpha);
}

// Arguments: pickup, whether it stays in place, gravity for one that does not.
void Pickup__SetStationary(ts_Actor* ts, int thread) {
    int stationary = 1;
    CPickup* pickup = (CPickup*)ts_PopActor(ts, thread, 1);
    if (!ts_PopInt(ts, thread)) stationary = 0;
    float gravity = ts_PopFloat(ts, thread);
    if (pickup) {
        CPickup__SetStationary(pickup, stationary);
        if (!stationary) pickup->gravity = gravity;
    }
}

// Arguments: pickup, seconds.
void Pickup__SetDeathTimer(ts_Actor* ts, int thread) {
    CActor* pickup = ts_PopActor(ts, thread, 1);
    float life = ts_PopFloat(ts, thread);
    if (pickup) CPickup__SetDeathTimer((CPickup*)pickup, life);
}

// Makes the pickup of this name come back at once if it waits for that.
void Pickup__ForceRespawnNextFrame(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CPickup* pickup = (CPickup*)CActorMgr__FindSimpleByName(name);
    if (pickup && pickup->respawnLeft > 0.0f) pickup->respawnLeft = 0.001f;
    if (owned && name) delete[] name;
}
}

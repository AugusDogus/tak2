// Script natives of CSimple: ignored actor, distances, carrier, level of detail, shadow, surface, scale, alpha, activity.
#define OWNS_801D938C
#include "game/functions.h"
#include "game/script.h"
#include "game/simple.h"
#include "math/geom.h"

extern "C" {
extern S32 gShadows;
extern U32 lbl_80405708;    // EVENT_TO_ACTORS once the game runs, added to CActor::deathEvents
}

static inline CSimple* Self(ts_Actor* ts) { return (CSimple*)ts->actorInfo.actor; }

static inline CSimple* PopSimple(ts_Actor* ts, int thread) { return (CSimple*)ts_PopActor(ts, thread, 0); }

static inline void PopVector(ts_Actor* ts, int thread, Vec3f& v) {
    v.z = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.x = ts_PopFloat(ts, thread);
}

extern "C" {

// Arguments: actor, the actor that it passes through from now on, or 0 for none.
void Simple__IgnoreActorForCollision(ts_Actor* ts, int thread) {
    CActor* ignored = ts_PopActor(ts, thread, 1);
    CSimple* actor = PopSimple(ts, thread);
    if (ignored) {
        ActorInterface* shape = (ActorInterface*)ignored->collision;
        actor->ignoreInterface = shape;
        if (shape) {
            actor->ignoreActor = shape->ActorInterface_v05();
            CActor* other = actor->ignoreInterface->ActorInterface_v05();
            U32 group = lbl_80405708;
            actor->ignoredActor = other;
            if (group) other->deathEvents |= group;
        } else {
            actor->ignoreActor = 0;
            actor->ignoredActor = 0;
        }
    } else {
        actor->ignoreInterface = 0;
        actor->ignoreActor = 0;
        actor->ignoredActor = 0;
    }
}

void Simple__GetDistanceSquaredToTarget(ts_Actor* ts, int thread) {
    Vec3f target;
    PopVector(ts, thread, target);
    ts_PushFloat(ts, thread, CSimple__GetDistanceSquaredTo((char*)Self(ts), &target.x));
}

// The XZ forms take x and z of the point.
void Simple__GetXZDistanceSquaredToTarget(ts_Actor* ts, int thread) {
    Vec3f target;
    SetZ(target, ts_PopFloat(ts, thread));
    target.x = ts_PopFloat(ts, thread);
    CSimple* self = Self(ts);
    SetY(target, self->pos.y);
    ts_PushFloat(ts, thread, CSimple__GetDistanceSquaredTo((char*)self, &target.x));
}

void Simple__GetXZDistanceToTarget(ts_Actor* ts, int thread) {
    Vec3f target;
    SetZ(target, ts_PopFloat(ts, thread));
    target.x = ts_PopFloat(ts, thread);
    const Vec3f& pos = Self(ts)->pos;
    SetY(target, pos.y);
    Vec3f delta = pos - target;
    ts_PushFloat(ts, thread, delta.Length());
}

void Simple__ClearCarrier(ts_Actor* ts) { CSimple__SetCarrier(Self(ts), 0, 0xFF, 1.0f); }

// Arguments: actor, seconds until it has the heading of its carrier.
void Simple__ActorAlignToCarrier(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    PopSimple(ts, thread)->alignToCarrier = seconds;
}

void Simple__ActorDestroyShadow(ts_Actor* ts, int thread) { CSimple__DestroyShadow(PopSimple(ts, thread)); }

void Simple__SetCarrierDelta(ts_Actor* ts, int thread) {
    Vec3f delta;
    PopVector(ts, thread, delta);
    Self(ts)->carrierDelta = delta;
}

// Arguments: the angles relative to the bone, z first, then the actor.
void Simple__SetCarrierOrientToBone(ts_Actor* ts, int thread) {
    Vec3f angles;
    Vec3f& yz = angles;     // the code needs y and z written through a reference made before the first call
    CSimple* actor = PopSimple(ts, thread);
    angles.x = ts_PopFloat(ts, thread);
    yz.y = ts_PopFloat(ts, thread);
    yz.z = ts_PopFloat(ts, thread);
    actor->carrierBoneAngles = angles;
    actor->carrierOrientToBone = 1;
}

void Simple__ClearCarrierOrientToBone(ts_Actor* ts, int thread) {
    CSimple* actor = PopSimple(ts, thread);
    actor->carrierBoneAngles.Zero();
    actor->carrierOrientToBone = 0;
}

// Pushes how far the actor has to turn to the given heading, -pi to pi.
void Simple__GetDeltaYAngle(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, WrapPi(ts_PopFloat(ts, thread) - Self(ts)->angles.y));
}

void Simple__SetActiveLOD(ts_Actor* ts, int thread) {
    CSimple* actor = PopSimple(ts, thread);
    actor->activeLOD = ts_PopInt(ts, thread);
}

void Simple__GetCurrentLOD(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, PopSimple(ts, thread)->currentLOD); }

// Arguments: length and width of the shadow.
void Simple__AddShadow(ts_Actor* ts, int thread) {
    float width = ts_PopFloat(ts, thread);
    float length = ts_PopFloat(ts, thread);
    CSimple__AddShadow(Self(ts), width, length);
}

// The argument is inverted: a nonzero value shows the shadow.
void Simple__HideShadow(ts_Actor* ts, int thread) {
    int show = ts_PopInt(ts, thread) != 0;
    CSimple__HideShadow(Self(ts), show);
}

void Simple__SetShadowAlpha(ts_Actor* ts, int thread) {
    float alpha = ts_PopFloat(ts, thread);
    CSimple__SetShadowAlpha((char*)Self(ts), alpha);
}

// Arguments: alpha, seconds until it is reached.
void Simple__ShadowAlphaToTarget(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    float alpha = ts_PopFloat(ts, thread);
    Render__FadeShadow(gShadows, Self(ts)->shadow, alpha, seconds);
}

void Simple__SetSurfaceType(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CSimple__SetSurfaceTypeByName(Self(ts), name, 0);
    if (owned) Heap_Delete(name);
}

// The scale is multiplied by the source scale.
void Simple__SetScale(ts_Actor* ts, int thread) {
    Vec3f scale;
    PopVector(ts, thread, scale);
    CSimple__SetScale(PopSimple(ts, thread), &scale);
}

// Pushes the scale with the source scale in it.
void Simple__GetScale(ts_Actor* ts, int thread) {
    Vec3f scale = PopSimple(ts, thread)->scale;
    ts_PushFloat(ts, thread, scale.x);
    ts_PushFloat(ts, thread, Y(scale));
    ts_PushFloat(ts, thread, Z(scale));
}

void Simple__SetSourceScale(ts_Actor* ts, int thread) {
    Vec3f scale;
    PopVector(ts, thread, scale);
    CSimple__SetSourceScale((char*)Self(ts), &scale);
}

// Arguments: scale, seconds until it is reached, whether the actor dies then.
void Simple__ScaleToTarget(ts_Actor* ts, int thread) {
    int die = ts_PopInt(ts, thread) != 0;
    float seconds = ts_PopFloat(ts, thread);
    Vec3f scale;
    PopVector(ts, thread, scale);
    CSimple__ScaleToTarget(Self(ts), &scale, seconds, 0.0f, die);
}

void Simple__SetAlpha(ts_Actor* ts, int thread) {
    float alpha = ts_PopFloat(ts, thread);
    CSimple__SetAlpha(Self(ts), alpha);
}

// Arguments: alpha, seconds until it is reached, whether the actor dies then.
void Simple__AlphaToTarget(ts_Actor* ts, int thread) {
    int die = ts_PopInt(ts, thread) != 0;
    float seconds = ts_PopFloat(ts, thread);
    float alpha = ts_PopFloat(ts, thread);
    CSimple__AlphaToTarget(Self(ts), alpha, seconds, die);
}

void Simple__GetProtagonistOn(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, (int)Self(ts)->protagonistOn); }

void Simple__ForceFirstFrame(ts_Actor* ts) { Self(ts)->forceFirstFrame = 1; }

// Arguments: actor, number of an animation player. The player gets the frame of the same player of this actor.
void Simple__SyncAnim(ts_Actor* ts, int thread) {
    int player = ts_PopInt(ts, thread);
    CSimple* actor = PopSimple(ts, thread);
    actor->ts->players[player].frame = Self(ts)->ts->players[player].frame;
}

void Simple__SetAndLockEnvActive(ts_Actor* ts, int thread) {
    int active = ts_PopInt(ts, thread) != 0;
    CSimple* actor = PopSimple(ts, thread);
    actor->envActive = active;
    actor->envActiveLocked = 1;
    CSimple__UpdateCollisionMask(actor);
}
}

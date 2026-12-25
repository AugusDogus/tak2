// Script natives of CSimple: its angles, turning to an angle or a point, and its bounding box.
#define OWNS_801D938C
#include "game/functions.h"
#include "game/script.h"
#include "game/simple.h"
#include "math/mtx.h"

static inline CSimple* Self(ts_Actor* ts) { return (CSimple*)ts->actorInfo.actor; }

static inline CSimple* PopSimple(ts_Actor* ts, int thread) { return (CSimple*)ts_PopActor(ts, thread, 0); }

static inline void PopVector(ts_Actor* ts, int thread, Vec3f& v) {
    v.z = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.x = ts_PopFloat(ts, thread);
}

static inline void PushVector(ts_Actor* ts, int thread, const Vec3f& v) {
    ts_PushFloat(ts, thread, v.x);
    ts_PushFloat(ts, thread, v.y);
    ts_PushFloat(ts, thread, v.z);
}

extern "C" {

// Arguments: the three angles, then the actor.
void Simple__SetRot(ts_Actor* ts, int thread) {
    CSimple* actor = PopSimple(ts, thread);
    fn_80205704(actor, ts_PopFloat(ts, thread));
    fn_80205680(actor, ts_PopFloat(ts, thread));
    fn_80205600(actor, ts_PopFloat(ts, thread));
    actor->Actor_v20();
    actor->Actor_v17();
}

void Simple__GetRot(ts_Actor* ts, int thread) { PushVector(ts, thread, PopSimple(ts, thread)->angles); }

void Simple__SetRotVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVector(ts, thread, vel);
    fn_80206750((char*)PopSimple(ts, thread), &vel.x);
}

void Simple__GetRotVel(ts_Actor* ts, int thread) { PushVector(ts, thread, PopSimple(ts, thread)->angVel); }

// The sizes of the box are full widths, before scaling.
void Simple__GetOBBXSize(ts_Actor* ts, int thread) {
    float half = Self(ts)->obbHalfSize.x;
    ts_PushFloat(ts, thread, half + half);
}

void Simple__GetOBBYSize(ts_Actor* ts, int thread) {
    float half = Self(ts)->obbHalfSize.y;
    ts_PushFloat(ts, thread, half + half);
}

void Simple__GetOBBZSize(ts_Actor* ts, int thread) {
    float half = Self(ts)->obbHalfSize.z;
    ts_PushFloat(ts, thread, half + half);
}

// Puts the bottom of the box at the height of the actor.
void Simple__ResetOBBYCenter(ts_Actor* ts) {
    CSimple* self = Self(ts);
    self->obbCenterLocal.y = self->obbHalfSize.y;
}

void Simple__SetOBBXSize(ts_Actor* ts, int thread) {
    float size = ts_PopFloat(ts, thread);
    fn_80205190(Self(ts), size);
}

void Simple__SetOBBYSize(ts_Actor* ts, int thread) {
    float size = ts_PopFloat(ts, thread);
    fn_802052A4(Self(ts), size);
}

void Simple__SetOBBZSize(ts_Actor* ts, int thread) {
    float size = ts_PopFloat(ts, thread);
    fn_802053BC(Self(ts), size);
}

// Moves the box with the actor, also when obbInWorldLocked is set.
static inline void UpdateObbCenter(CSimple* actor) {
    actor->obbCenter = actor->obbCenterLocal * actor->rot + actor->pos;
}

// Moves the box by a local offset, given before scaling.
void Simple__MoveOBB(ts_Actor* ts, int thread) {
    Vec3f offset;
    PopVector(ts, thread, offset);
    CSimple* self = Self(ts);
    self->obbCenterLocal += offset * Mat33(self->scale);
    UpdateObbCenter(self);
}

static inline void SetObbCenter(CSimple* actor, const Vec3f& center) {
    actor->obbCenterLocal = center;
    UpdateObbCenter(actor);
}

// Arguments: actor and the local centre, which is not scaled here.
void Simple__SetOBBCenter(ts_Actor* ts, int thread) {
    float z = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float x = ts_PopFloat(ts, thread);
    SetObbCenter(PopSimple(ts, thread), Vec3f(x, y, z));
}

// Pushes the unit vector from the point to the actor.
void Simple__GetVectorAwayFromTarget(ts_Actor* ts, int thread) {
    Vec3f target;
    Vec3f away;
    PopVector(ts, thread, target);
    fn_8020794C((char*)Self(ts), &target.x, &away.x);
    PushVector(ts, thread, away);
}

// Arguments: point, seconds that the turn takes.
void Simple__YRotateToFaceTarget(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    fn_80206454((char*)Self(ts), &target.x, seconds, 0.0f);
}

void Simple__YRotateToFaceAwayFromTarget(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    fn_80206514((char*)Self(ts), &target.x, seconds, 0.0f);
}

// Arguments: point, turning speed in radians per second.
void Simple__YRotateToFaceTargetRotVel(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    fn_802065D4((char*)Self(ts), &target.x, speed, 0.0f);
}

// RotateTo<axis>Angle takes the angle, the seconds that the turn takes and the seconds before it starts. The forms with Actor
// take the actor first, those with RotVel a speed in radians per second instead of the time.
void Simple__RotateToXAngle(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_802057D4(Self(ts), angle, seconds, delay);
}

void Simple__RotateToXAngleActor(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_802057D4(PopSimple(ts, thread), angle, seconds, delay);
}

void Simple__RotateToXAngleRotVel(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_80205974((char*)Self(ts), angle, speed, delay, 0.0f);
}

void Simple__RotateToYAngle(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_80205B5C(Self(ts), angle, seconds, delay);
}

void Simple__RotateToYAngleActor(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_80205B5C(PopSimple(ts, thread), angle, seconds, delay);
}

// The angle is added to the current one.
void Simple__RotateToYAngleRelative(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_802062BC(Self(ts), angle, seconds, delay);
}

void Simple__RotateToYAngleRotVel(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_80205D20(Self(ts), angle, speed, delay, 0.0f);
}

void Simple__RotateToZAngle(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_80205F14((char*)Self(ts), angle, seconds, delay);
}

void Simple__RotateToZAngleActor(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_80205F14((char*)PopSimple(ts, thread), angle, seconds, delay);
}

void Simple__RotateToZAngleRotVel(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    fn_802060C4((char*)Self(ts), angle, speed, delay, 0.0f);
}

void Simple__RotatingToAngle(ts_Actor* ts, int thread) {
    CSimple* self = Self(ts);
    int rotating = 0;
    if (self->rotatingToX || self->rotatingToY || self->rotatingToZ) rotating = 1;
    ts_PushInt(ts, thread, rotating);
}

void Simple__RotatingToXAngle(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, Self(ts)->rotatingToX); }

void Simple__RotatingToYAngle(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, Self(ts)->rotatingToY); }

void Simple__RotatingToZAngle(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, Self(ts)->rotatingToZ); }

// Stops all turning, also that of Simple__SetRotVel.
void Simple__ClearRotateToAngle(ts_Actor* ts) { fn_8020B4F8(Self(ts)); }
}

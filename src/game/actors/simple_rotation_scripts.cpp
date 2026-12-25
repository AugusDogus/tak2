// Script natives of CSimple: its angles, turning to an angle or a point, and its bounding box.
#include "game/functions.h"
#include "game/script.h"
#include "game/inline/script_args.h"
#include "game/simple.h"
#include "math/mtx.h"

extern "C" {

// Arguments: the three angles, then the actor.
void Simple__SetRot(ts_Actor* ts, int thread) {
    CSimple* actor = PopSimple(ts, thread);
    CSimple__SetAngleZ(actor, ts_PopFloat(ts, thread));
    CSimple__SetAngleY(actor, ts_PopFloat(ts, thread));
    CSimple__SetAngleX(actor, ts_PopFloat(ts, thread));
    actor->UpdateInstanceMatrix();
    actor->OnMoved();
}

void Simple__GetRot(ts_Actor* ts, int thread) { PushVector(ts, thread, PopSimple(ts, thread)->angles); }

void Simple__SetRotVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVector(ts, thread, vel);
    CSimple__SetRotVel(PopSimple(ts, thread), &vel);
}

void Simple__GetRotVel(ts_Actor* ts, int thread) { PushVector(ts, thread, PopSimple(ts, thread)->angVel); }

// The sizes of the box are full widths, before scaling.
void Simple__GetOBBXSize(ts_Actor* ts, int thread) {
    float half = SelfSimple(ts)->obbHalfSize.x;
    ts_PushFloat(ts, thread, half + half);
}

void Simple__GetOBBYSize(ts_Actor* ts, int thread) {
    float half = SelfSimple(ts)->obbHalfSize.y;
    ts_PushFloat(ts, thread, half + half);
}

void Simple__GetOBBZSize(ts_Actor* ts, int thread) {
    float half = SelfSimple(ts)->obbHalfSize.z;
    ts_PushFloat(ts, thread, half + half);
}

// Puts the bottom of the box at the height of the actor.
void Simple__ResetOBBYCenter(ts_Actor* ts) {
    CSimple* self = SelfSimple(ts);
    self->obbCenterLocal.y = self->obbHalfSize.y;
}

void Simple__SetOBBXSize(ts_Actor* ts, int thread) {
    float size = ts_PopFloat(ts, thread);
    CSimple__SetBoxSizeX(SelfSimple(ts), size);
}

void Simple__SetOBBYSize(ts_Actor* ts, int thread) {
    float size = ts_PopFloat(ts, thread);
    CSimple__SetBoxSizeY(SelfSimple(ts), size);
}

void Simple__SetOBBZSize(ts_Actor* ts, int thread) {
    float size = ts_PopFloat(ts, thread);
    CSimple__SetBoxSizeZ(SelfSimple(ts), size);
}

// Moves the box with the actor, also when obbInWorldLocked is set.
static inline void UpdateObbCenter(CSimple* actor) {
    actor->obbCenter = actor->obbCenterLocal * actor->rot + actor->pos;
}

// Moves the box by a local offset, given before scaling.
void Simple__MoveOBB(ts_Actor* ts, int thread) {
    Vec3f offset;
    PopVector(ts, thread, offset);
    CSimple* self = SelfSimple(ts);
    self->obbCenterLocal += offset * Mat33(self->scale);
    UpdateObbCenter(self);
}

// The linker dropped the function here, only its constants are left. The body is a guess: puts the center of the box above the origin of the actor.
void Simple__Dropped1(ts_Actor* ts)
{
    SelfSimple(ts)->obbCenterLocal.x = 0.0f;
    UpdateObbCenter(SelfSimple(ts));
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
    CSimple__GetVectorAwayFrom(SelfSimple(ts), &target, &away);
    PushVector(ts, thread, away);
}

// Arguments: point, seconds that the turn takes.
void Simple__YRotateToFaceTarget(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    CSimple_YRotateToFaceTarget(SelfSimple(ts), &target, seconds, 0.0f);
}

void Simple__YRotateToFaceAwayFromTarget(ts_Actor* ts, int thread) {
    float seconds = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    CSimple_YRotateToFaceAwayFromTarget(SelfSimple(ts), &target, seconds, 0.0f);
}

// Arguments: point, turning speed in radians per second.
void Simple__YRotateToFaceTargetRotVel(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    CSimple_YRotateToFaceTargetRotVel(SelfSimple(ts), &target, speed, 0.0f);
}

// The linker dropped the function here, only its constants are left. The body is a guess: the same for another actor.
void Simple__Dropped2(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Vec3f target;
    PopVector(ts, thread, target);
    CSimple_YRotateToFaceTargetRotVel(PopSimple(ts, thread), &target, speed, 0.0f);
}

// The linker dropped the function here, only its constants are left. The body is a guess: pushes how far the actor has to turn to face a point.
void Simple__Dropped3(ts_Actor* ts, int thread) {
    Vec3f target;
    PopVector(ts, thread, target);
    CSimple* self = SelfSimple(ts);
    float yaw = YawN(target - self->pos);
    ts_PushFloat(ts, thread, WrapPi(yaw - self->angles.y));
}

// RotateTo<axis>Angle takes the angle, the seconds that the turn takes and the seconds before it starts. The forms with Actor
// take the actor first, those with RotVel a speed in radians per second instead of the time.
void Simple__RotateToXAngle(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToXAngle(SelfSimple(ts), angle, seconds, delay);
}

void Simple__RotateToXAngleActor(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToXAngle(PopSimple(ts, thread), angle, seconds, delay);
}

void Simple__RotateToXAngleRotVel(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToXAngleRotVel(SelfSimple(ts), angle, speed, delay, 0.0f);
}

void Simple__RotateToYAngle(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToYAngle(SelfSimple(ts), angle, seconds, delay);
}

void Simple__RotateToYAngleActor(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToYAngle(PopSimple(ts, thread), angle, seconds, delay);
}

// The angle is added to the current one.
void Simple__RotateToYAngleRelative(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToYAngleRelative(SelfSimple(ts), angle, seconds, delay);
}

void Simple__RotateToYAngleRotVel(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToYAngleRotVel(SelfSimple(ts), angle, speed, delay, 0.0f);
}

void Simple__RotateToZAngle(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToZAngle(SelfSimple(ts), angle, seconds, delay);
}

void Simple__RotateToZAngleActor(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToZAngle(PopSimple(ts, thread), angle, seconds, delay);
}

void Simple__RotateToZAngleRotVel(ts_Actor* ts, int thread) {
    float delay = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    CSimple__RotateToZAngleRotVel(SelfSimple(ts), angle, speed, delay, 0.0f);
}

void Simple__RotatingToAngle(ts_Actor* ts, int thread) {
    CSimple* self = SelfSimple(ts);
    int rotating = 0;
    if (self->rotatingToX || self->rotatingToY || self->rotatingToZ) rotating = 1;
    ts_PushInt(ts, thread, rotating);
}

void Simple__RotatingToXAngle(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, SelfSimple(ts)->rotatingToX); }

void Simple__RotatingToYAngle(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, SelfSimple(ts)->rotatingToY); }

void Simple__RotatingToZAngle(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, SelfSimple(ts)->rotatingToZ); }

// Stops all turning, also that of Simple__SetRotVel.
void Simple__ClearRotateToAngle(ts_Actor* ts) { CSimple__ClearRotateToAngle(SelfSimple(ts)); }
}

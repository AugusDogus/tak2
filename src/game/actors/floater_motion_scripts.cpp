// Script natives of the floaters: points and headings on paths, facing, velocities, starting a path; directions of actors.
#define OWNS_801DC5B0
#include "game/functions.h"
#include "game/actor.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/script.h"

extern "C" void SetStationary(CFloater* floater, int stationary) asm("CFloater__SetStationary");

static inline CFloater* Floater(ts_Actor* ts) { return (CFloater*)ts->actorInfo.actor; }
static inline CFloater* PopFloater(ts_Actor* ts, int thread) { return (CFloater*)ts_PopActor(ts, thread, 0); }
static inline void PopVec(ts_Actor* ts, int thread, Vec3f& v) {
    v.z = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.x = ts_PopFloat(ts, thread);
}
static inline void PushVec(ts_Actor* ts, int thread, const Vec3f& v) {
    ts_PushFloat(ts, thread, v.x);
    ts_PushFloat(ts, thread, v.y);
    ts_PushFloat(ts, thread, v.z);
}
static inline float Pitch(const Vec3f& dir) { return Atan2N(-dir.y, LenXZ(dir)); }

extern "C" {
void Floater__SetPathKeepOriginalOrient(ts_Actor* ts, int thread) {
    int keep = ts_PopInt(ts, thread) != 0;
    Floater(ts)->keepOrient = keep;
}

void Floater__SetPathKeepOriginalOrientActor(ts_Actor* ts, int thread) {
    int keep = ts_PopInt(ts, thread) != 0;
    PopFloater(ts, thread)->keepOrient = keep;
}

// Point on its own path, t from 0 to 1.
void Floater__GetPathPointFromT(ts_Actor* ts, int thread) {
    float t = ts_PopFloat(ts, thread);
    Path* path = Floater(ts)->path;
    Vec3f point = path->EvaluateAtDistance(t * CPath__GetLength(path));
    PushVec(ts, thread, point);
}

// Point on any path. The distance is limited to the path, or wrapped if the path is closed (SplinePath__WrapDistance).
void Floater__GetPathPointFromDistance(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    distance = SplinePath__WrapDistance(path, distance);
    Vec3f point = path->EvaluateAtDistance(distance);
    PushVec(ts, thread, point);
}

// Heading of its path where it is now.
void Floater__GetPathHeading(ts_Actor* ts, int thread) {
    PathFollower& follower = *Floater(ts);
    Vec3f dir = follower.path->GetTangentAtDistance(follower.distance);
    ts_PushFloat(ts, thread, YawN(dir));
}

// Heading (flag set) or pitch of any path at a distance; a path that climbs has a negative pitch.
void Floater__GetPathHeadingOrPitchFromDistance(ts_Actor* ts, int thread) {
    int heading = ts_PopInt(ts, thread) != 0;
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    distance = SplinePath__WrapDistance(path, distance);
    Vec3f dir = path->GetTangentAtDistance(distance);
    float angle;
    if (heading) {
        // Not the inline: the compiler would join its call of atan2f with that of Pitch.
        float x = dir.x, z = dir.z;
        if (z == 0.0f) {
            if (x == 0.0f) angle = 0.0f;
            else if (x > 0.0f) angle = lbl_80406F68 * 0.5f;
            else angle = -lbl_80406F68 * 0.5f;
        } else {
            angle = atan2f(x, z);
        }
    } else {
        angle = Pitch(dir);
    }
    ts_PushFloat(ts, thread, angle);
}

void Floater__SetFaceMovementDirection(ts_Actor* ts, int thread) {
    int face = ts_PopInt(ts, thread) != 0;
    Floater(ts)->faceMovementDirection = face;
}

void Floater__SetFaceDirectionForward(ts_Actor* ts, int thread) {
    int face = ts_PopInt(ts, thread) != 0;
    Floater(ts)->faceForward = face;
}

void Floater__SetStationary(ts_Actor* ts, int thread) {
    int stationary = ts_PopInt(ts, thread) != 0;
    SetStationary(Floater(ts), stationary);
}

void Floater__SetAngularVelocity(ts_Actor* ts, int thread) {
    Vec3f angVel;
    PopVec(ts, thread, angVel);
    Floater(ts)->angVel = angVel;
}

void Floater__RequestXVelocity(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Floater(ts)->requestedVel.x = speed;
}

void Floater__RequestYVelocity(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Floater(ts)->requestedVel.y = speed;
}

void Floater__RequestZVelocity(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    Floater(ts)->requestedVel.z = speed;
}

// Puts a floater on the path with a name. A setting of 0 (speeds, delay) or 0x7FFFFFFF (switches) leaves the old value.
void Floater__InitPathInfo(ts_Actor* ts, int thread) {
    int owned;
    int calcIn3D = ts_PopInt(ts, thread);
    int boundedWithMate = ts_PopInt(ts, thread);
    int orientYAngleOnly = ts_PopInt(ts, thread);
    int faceMovementDirection = ts_PopInt(ts, thread);
    int reverseAtEnd = ts_PopInt(ts, thread);
    int keepOrient = ts_PopInt(ts, thread);
    int trueGroundTest = ts_PopInt(ts, thread);
    int dropOnGround = ts_PopInt(ts, thread);
    float resetDelay = ts_PopFloat(ts, thread);
    float maxG = ts_PopFloat(ts, thread);
    float accel = ts_PopFloat(ts, thread);
    float targetSpeed = ts_PopFloat(ts, thread);
    float initSpeed = ts_PopFloat(ts, thread);
    char* name = ts_PopString(ts, thread, &owned);
    CFloater* floater = PopFloater(ts, thread);
    PathFollower& follower = *floater;
    floater->PathFollower_v02(name, initSpeed, targetSpeed, accel, maxG, resetDelay, dropOnGround, trueGroundTest, keepOrient,
        reverseAtEnd, faceMovementDirection, orientYAngleOnly, boundedWithMate, calcIn3D, 1);
    int hasPath = 0;
    if (follower.path != 0) hasPath = 1;
    floater->followingPath = hasPath;
    if (owned && name) delete[] name;
}

// Pushes 1 when a floater is at the end of its path or has passed the end of a closed one.
void Floater__PtrIsPathComplete(ts_Actor* ts, int thread) {
    PathFollower& follower = *PopFloater(ts, thread);
    int complete = 0;
    if (follower.atEndPoint || follower.wrapped) complete = 1;
    ts_PushInt(ts, thread, complete);
}

// The direction it faces, times a length.
void Actor__GetForwardVector(ts_Actor* ts, int thread) {
    Vec3f forward;
    CActor* actor = ts->actorInfo.actor;
    float length = ts_PopFloat(ts, thread);
    forward = Unit(actor->rot.Fwd()) * length;
    PushVec(ts, thread, forward);
}

void Actor__GetForwardVectorActor(ts_Actor* ts, int thread) {
    Vec3f forward;
    CActor* actor = ts_PopActor(ts, thread, 0);
    float length = ts_PopFloat(ts, thread);
    forward = Unit(actor->rot.Fwd()) * length;
    PushVec(ts, thread, forward);
}

// Unlike the other natives this one takes x first and pushes z first.
void Actor__GetWorldPosFromLocalPos(ts_Actor* ts, int thread) {
    Vec3f local;
    Vec3f* p = &local;
    CActor* actor = ts_PopActor(ts, thread, 0);
    local.x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    Vec3f world = local * actor->rot + actor->pos;
    ts_PushFloat(ts, thread, world.z);
    ts_PushFloat(ts, thread, world.y);
    ts_PushFloat(ts, thread, world.x);
}
}

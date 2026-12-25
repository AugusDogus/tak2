// Script natives that move a CFloater: its velocity, the path it follows, moves to a point.
#include "game/functions.h"
#include "math/mtx.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/script.h"
#include "game/inline/script_args.h"

// Floater__MoveToSmoothSecondsTargetVel pops x, y, z.
static inline void PopVecForward(ts_Actor* ts, int thread, Vec3f* v) {
    v->x = ts_PopFloat(ts, thread);
    v->y = ts_PopFloat(ts, thread);
    v->z = ts_PopFloat(ts, thread);
}

extern "C" {
void Floater__SetVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVector(ts, thread, vel);
    SelfFloater(ts)->vel = vel;
}

// Highest acceleration in turns of the path, in g.
void Floater__SetTurningGeesMaximum(ts_Actor* ts, int thread) {
    float gees = ts_PopFloat(ts, thread);
    SelfFloater(ts)->maxGees = gees;
}

void Floater__AddVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVector(ts, thread, vel);
    SelfFloater(ts)->vel += vel;
}

// The velocity is given in the axes of the floater.
void Floater__SetRelativeVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVector(ts, thread, vel);
    CFloater* self = SelfFloater(ts);
    vel = vel * self->rot;
    self->vel = vel;
}

// On a path the speed changes at once, otherwise it is that of the next move to a point.
void Floater__SetSpeed(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CFloater* self = SelfFloater(ts);
    if (self->followingPath) {
        self->SetTargetSpeed(speed);
        self->SetSpeed(speed);
    } else {
        self->moveSpeed = speed;
    }
}

void Floater__GetSpeed(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    if (self->followingPath) ts_PushFloat(ts, thread, self->speed);
    else ts_PushFloat(ts, thread, self->moveSpeed);
}

// Pops the name of the path and the floater.
void Floater__SetPath(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CFloater* floater = PopFloater(ts, thread);
    Path* path = PathManager__FindPath(GetPathMgr(), name, PathManager::kAllGroups);
    floater->SetPath(path);
    floater->actor = floater;
    if (owned && name) delete[] name;
}

// Without a path it stays off. Switching it off also stops the turning.
void Floater__SetFollowingPath(ts_Actor* ts, int thread) {
    int follow = ts_PopInt(ts, thread) != 0;
    CFloater* self = SelfFloater(ts);
    self->followingPath = follow && self->path;
    if (!follow) self->angVel.Set(0.0f, 0.0f, 0.0f);
}

void Floater__GetFollowingPath(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, SelfFloater(ts)->followingPath);
}

// The linker dropped the function here, only its constants are left. The body is a guess: from now on it aims for its cruise speed forwards.
void Floater__Dropped1(ts_Actor* ts) { SelfFloater(ts)->Accelerate(0.0f); }

// From now on it aims for its cruise speed backwards along the path.
void Floater__PathReverse(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    self->AccelerateBackwards(0.0f);
}

void Floater__PathReverseAtEnd(ts_Actor* ts, int thread) {
    int reverse = ts_PopInt(ts, thread);
    SelfFloater(ts)->reverseAtEnd = reverse == 1;
}

// Pops a point and a path. Pushes the distance along the path to its place nearest to the point.
void Floater__GetNearestPathDistance(ts_Actor* ts, int thread) {
    Vec3f point;
    PopVector(ts, thread, point);
    Path* path = (Path*)ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, path->GetNearestDistance(point));
}

void Floater__HasPath(ts_Actor* ts, int thread) {
    if (SelfFloater(ts)->path) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Moves to a height with the speed of Floater__SetSpeed. x and z of the point are not set, the move uses y only.
void Floater__MoveToYPos(ts_Actor* ts, int thread) {
    Vec3f to;
    CFloater* self = SelfFloater(ts);
    to.y = ts_PopFloat(ts, thread);
    CFloater__MoveToPosOnAxes(self, &to, 0.0f, MOVE_AXIS_Y);
}

// Pops the point, the seconds, and 1 to start at rest or 0 to start with the velocity it has. The move ends at rest.
void Floater__MoveToSmoothSeconds(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    Vec3f to(ts_PopFloat(ts, thread), ts_PopFloat(ts, thread), ts_PopFloat(ts, thread));     // z is popped first
    float seconds = ts_PopFloat(ts, thread);
    int fromRest = ts_PopInt(ts, thread) != 0;
    Vec3f startVel;
    if (fromRest) {
        startVel.x = 0.0f;
        startVel.y = 0.0f;
        startVel.z = 0.0f;
    } else {
        startVel = self->vel;
    }
    Vec3f endVel;
    endVel.x = 0.0f;
    endVel.y = 0.0f;
    endVel.z = 0.0f;
    CFloater__MoveToPosOnCurve(self, &to, &startVel, &endVel, seconds);
}

// As Floater__MoveToSmoothSeconds, but pops the velocity at the end after the point.
void Floater__MoveToSmoothSecondsTargetVel(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    Vec3f to;
    PopVecForward(ts, thread, &to);
    Vec3f endVel;
    PopVecForward(ts, thread, &endVel);
    float seconds = ts_PopFloat(ts, thread);
    int fromRest = ts_PopInt(ts, thread) != 0;
    Vec3f startVel;
    if (fromRest) {
        startVel.x = 0.0f;
        startVel.y = 0.0f;
        startVel.z = 0.0f;
    } else {
        startVel = self->vel;
    }
    CFloater__MoveToPosOnCurve(self, &to, &startVel, &endVel, seconds);
}

// Moves to a point with the speed of Floater__SetSpeed.
void Floater__MoveToPos(ts_Actor* ts, int thread) {
    Vec3f to;
    PopVector(ts, thread, to);
    SelfFloater(ts)->MoveToPos(&to, 0.0f);
}

// The linker dropped the function here, only its constants are left. The body is a guess: the same for another floater.
void Floater__Dropped2(ts_Actor* ts, int thread) {
    Vec3f to;
    PopVector(ts, thread, to);
    PopFloater(ts, thread)->MoveToPos(&to, 0.0f);
}

void Floater__MoveToPosSeconds(ts_Actor* ts, int thread) {
    Vec3f to;
    CFloater* floater = PopFloater(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    PopVector(ts, thread, to);
    floater->MoveToPos(&to, seconds);
}

void Floater__MovingToPos(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, SelfFloater(ts)->movingToPos);
}

// Also stops the floater on the axes of the move.
void Floater__ClearMoveToPos(ts_Actor* ts, int thread) {
    CFloater__SetMovingToPos(SelfFloater(ts), 0);
}

// Despite its name it pushes the place on the path as a fraction: 0 at the start, 1 at the end.
void Floater__GetPathDistanceFromT(ts_Actor* ts, int thread) {
    PathFollower& follower = *SelfFloater(ts);
    float length = CPath__GetLength(follower.path);
    ts_PushFloat(ts, thread, follower.distance / length);
}

void Floater__SetPathDistanceFromT(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    float t = ts_PopFloat(ts, thread);
    self->SetDistanceFromT(t);
}

void Floater__SetPathSetAtEndPoint(ts_Actor* ts, int thread) {
    int atEnd = ts_PopInt(ts, thread) != 0;
    SelfFloater(ts)->atEndPoint = atEnd;
}

// Pushes the path of a floater, 0 for none, and the distance along it (wrapped or limited to the length of the path).
void Floater__GetPathAndDistance(ts_Actor* ts, int thread) {
    PathFollower& follower = *PopFloater(ts, thread);
    float distance = 0.0f;
    if (follower.path) distance = SplinePath__WrapDistance((SplinePath*)(Path*)follower.path, follower.distance);
    ts_PushInt(ts, thread, (int)(Path*)follower.path);
    ts_PushFloat(ts, thread, distance);
}

void Floater__SetPathAndDistance(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    CFloater* self = SelfFloater(ts);
    PathFollower& follower = *self;
    self->SetPath(path);
    follower.distance = distance;
}

void Floater__SetPathAndDistanceActor(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    CFloater* floater = PopFloater(ts, thread);
    PathFollower& follower = *floater;
    floater->SetPath(path);
    follower.distance = distance;
}

// Pushes the index of the segment of the path that the floater is on.
void Floater__GetPathCurrentSegment(ts_Actor* ts, int thread) {
    PathFollower& follower = *SelfFloater(ts);
    SplinePath* path = (SplinePath*)(Path*)follower.path;
    ts_PushInt(ts, thread, SplinePath__FindSegment(path, SplinePath__WrapDistance(path, follower.distance)));
}

void Floater__GetPathCurrentSpeed(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, SelfFloater(ts)->speed);
}

void Floater__SetPathCurrentSpeed(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CFloater* self = SelfFloater(ts);
    self->SetSpeed(speed);
}

void Floater__SetPathCurrentSpeedActor(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CFloater* floater = PopFloater(ts, thread);
    floater->SetSpeed(speed);
}

void Floater__GetPathLength(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, CPath__GetLength(SelfFloater(ts)->path));
}

// Pushes 1 at the end of the path, or when a closed path has been passed once.
void Floater__IsPathComplete(ts_Actor* ts, int thread) {
    PathFollower& follower = *SelfFloater(ts);
    ts_PushInt(ts, thread, follower.atEndPoint || follower.wrapped);
}

// Pushes the place on the path nearest to the floater: 0 at the start, 1 at the end; 0 without a path.
void Floater__GetPathNearestT(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    float t = 0.0f;
    Path* path = self->path;
    if (path) t = path->GetNearestDistance(self->CActor::pos) / CPath__GetLength(path);
    ts_PushFloat(ts, thread, t);
}

void Floater__SetPathAccelerationMaximum(ts_Actor* ts, int thread) {
    CFloater* self = SelfFloater(ts);
    self->acceleration = ts_PopFloat(ts, thread);
}
}

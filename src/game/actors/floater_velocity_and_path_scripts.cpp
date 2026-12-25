// Script natives that move a CFloater: its velocity, the path it follows, moves to a point.
#define OWNS_801DAC70
#include "game/functions.h"
#include "math/mtx.h"
#include "game/floater.h"
#include "game/path.h"
#include "game/script.h"

extern "C" {
PathManager* GetPathManager() asm("GetPathMgr");
Path* FindPath(PathManager* paths, const char* name, int groupMask) asm("PathManager__FindPath");
// Moves on the axes of the mask (1 x, 2 y, 4 z); seconds 0: takes the time that CFloater::moveSpeed needs.
int MoveOnAxes(CFloater* floater, Vec3f* to, float seconds, int axes) asm("CFloater__MoveToPosOnAxes");
void MoveSmoothly(CFloater* floater, Vec3f* to, Vec3f* startVel, Vec3f* endVel, float seconds) asm("CFloater__MoveToPosOnCurve");
void SetMovingToPos(CFloater* floater, int moving) asm("CFloater__SetMovingToPos");
}

// The actor that the script runs on.
static inline CFloater* Self(ts_Actor* ts) { return (CFloater*)(CActor*)ts->actorInfo.actor; }
static inline CFloater* PopFloater(ts_Actor* ts, int thread) { return (CFloater*)ts_PopActor(ts, thread, 0); }
// Most natives pop a vector from its end: z, y, x.
static inline void PopVec(ts_Actor* ts, int thread, Vec3f* v) {
    v->z = ts_PopFloat(ts, thread);
    v->y = ts_PopFloat(ts, thread);
    v->x = ts_PopFloat(ts, thread);
}
// Floater__MoveToSmoothSecondsTargetVel pops x, y, z.
static inline void PopVecForward(ts_Actor* ts, int thread, Vec3f* v) {
    v->x = ts_PopFloat(ts, thread);
    v->y = ts_PopFloat(ts, thread);
    v->z = ts_PopFloat(ts, thread);
}

extern "C" {
void Floater__SetVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVec(ts, thread, &vel);
    Self(ts)->vel = vel;
}

// Highest acceleration in turns of the path, in g.
void Floater__SetTurningGeesMaximum(ts_Actor* ts, int thread) {
    float gees = ts_PopFloat(ts, thread);
    Self(ts)->maxGees = gees;
}

void Floater__AddVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVec(ts, thread, &vel);
    Self(ts)->vel += vel;
}

// The velocity is given in the axes of the floater.
void Floater__SetRelativeVel(ts_Actor* ts, int thread) {
    Vec3f vel;
    PopVec(ts, thread, &vel);
    CFloater* self = Self(ts);
    vel = vel * self->rot;
    self->vel = vel;
}

// On a path the speed changes at once, otherwise it is that of the next move to a point.
void Floater__SetSpeed(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CFloater* self = Self(ts);
    if (self->followingPath) {
        self->PathFollower_v15(speed);
        self->PathFollower_v16(speed);
    } else {
        self->moveSpeed = speed;
    }
}

void Floater__GetSpeed(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
    if (self->followingPath) ts_PushFloat(ts, thread, self->speed);
    else ts_PushFloat(ts, thread, self->moveSpeed);
}

// Pops the name of the path and the floater.
void Floater__SetPath(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    CFloater* floater = PopFloater(ts, thread);
    Path* path = FindPath(GetPathManager(), name, PathManager::kAllGroups);
    floater->PathFollower_v11(path);
    floater->actor = floater;
    if (owned && name) delete[] name;
}

// Without a path it stays off. Switching it off also stops the turning.
void Floater__SetFollowingPath(ts_Actor* ts, int thread) {
    int follow = ts_PopInt(ts, thread) != 0;
    CFloater* self = Self(ts);
    self->followingPath = follow && self->path;
    if (!follow) self->angVel.Set(0.0f, 0.0f, 0.0f);
}

void Floater__GetFollowingPath(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, Self(ts)->followingPath);
}

// From now on it aims for its cruise speed backwards along the path.
void Floater__PathReverse(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
    self->PathFollower_v21(0.0f);
}

void Floater__PathReverseAtEnd(ts_Actor* ts, int thread) {
    int reverse = ts_PopInt(ts, thread);
    Self(ts)->reverseAtEnd = reverse == 1;
}

// Pops a point and a path. Pushes the distance along the path to its place nearest to the point.
void Floater__GetNearestPathDistance(ts_Actor* ts, int thread) {
    Vec3f point;
    PopVec(ts, thread, &point);
    Path* path = (Path*)ts_PopInt(ts, thread);
    ts_PushFloat(ts, thread, path->GetNearestDistance(point));
}

void Floater__HasPath(ts_Actor* ts, int thread) {
    if (Self(ts)->path) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// x and z of the point are not set, the move uses y only.
void Floater__MoveToYPos(ts_Actor* ts, int thread) {
    Vec3f to;
    CFloater* self = Self(ts);
    to.y = ts_PopFloat(ts, thread);
    MoveOnAxes(self, &to, 0.0f, 2);
}

// Pops the point, the seconds, and 1 to start at rest or 0 to start with the velocity it has. The move ends at rest.
void Floater__MoveToSmoothSeconds(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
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
    MoveSmoothly(self, &to, &startVel, &endVel, seconds);
}

// As Floater__MoveToSmoothSeconds, but pops the velocity at the end after the point.
void Floater__MoveToSmoothSecondsTargetVel(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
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
    MoveSmoothly(self, &to, &startVel, &endVel, seconds);
}

// Moves to a point with the speed of Floater__SetSpeed.
void Floater__MoveToPos(ts_Actor* ts, int thread) {
    Vec3f to;
    PopVec(ts, thread, &to);
    Self(ts)->Floater_v56(&to, 0.0f);
}

void Floater__MoveToPosSeconds(ts_Actor* ts, int thread) {
    Vec3f to;
    CFloater* floater = PopFloater(ts, thread);
    float seconds = ts_PopFloat(ts, thread);
    PopVec(ts, thread, &to);
    floater->Floater_v56(&to, seconds);
}

void Floater__MovingToPos(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, Self(ts)->movingToPos);
}

// Also stops the floater on the axes of the move.
void Floater__ClearMoveToPos(ts_Actor* ts, int thread) {
    SetMovingToPos(Self(ts), 0);
}

// Despite its name it pushes the place on the path as a fraction: 0 at the start, 1 at the end.
void Floater__GetPathDistanceFromT(ts_Actor* ts, int thread) {
    PathFollower& follower = *Self(ts);
    float length = CPath__GetLength(follower.path);
    ts_PushFloat(ts, thread, follower.distance / length);
}

void Floater__SetPathDistanceFromT(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
    float t = ts_PopFloat(ts, thread);
    self->SetDistanceFromT(t);
}

void Floater__SetPathSetAtEndPoint(ts_Actor* ts, int thread) {
    int atEnd = ts_PopInt(ts, thread) != 0;
    Self(ts)->atEndPoint = atEnd;
}

// Pushes the path of a floater, 0 for none, and the distance along it (wrapped or limited to the length of the path).
void Floater__GetPathAndDistance(ts_Actor* ts, int thread) {
    PathFollower& follower = *PopFloater(ts, thread);
    float distance = 0.0f;
    if (follower.path) distance = SplinePath__WrapDistance(follower.path, follower.distance);
    ts_PushInt(ts, thread, (int)(Path*)follower.path);
    ts_PushFloat(ts, thread, distance);
}

void Floater__SetPathAndDistance(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    CFloater* self = Self(ts);
    PathFollower& follower = *self;
    self->PathFollower_v11(path);
    follower.distance = distance;
}

void Floater__SetPathAndDistanceActor(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Path* path = (Path*)ts_PopInt(ts, thread);
    CFloater* floater = PopFloater(ts, thread);
    PathFollower& follower = *floater;
    floater->PathFollower_v11(path);
    follower.distance = distance;
}

// Pushes the index of the segment of the path that the floater is on.
void Floater__GetPathCurrentSegment(ts_Actor* ts, int thread) {
    PathFollower& follower = *Self(ts);
    Path* path = follower.path;
    ts_PushInt(ts, thread, SplinePath__FindSegment(path, SplinePath__WrapDistance(path, follower.distance)));
}

void Floater__GetPathCurrentSpeed(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, Self(ts)->speed);
}

void Floater__SetPathCurrentSpeed(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CFloater* self = Self(ts);
    self->PathFollower_v16(speed);
}

void Floater__SetPathCurrentSpeedActor(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CFloater* floater = PopFloater(ts, thread);
    floater->PathFollower_v16(speed);
}

void Floater__GetPathLength(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, CPath__GetLength(Self(ts)->path));
}

// Pushes 1 at the end of the path, or when a closed path has been passed once.
void Floater__IsPathComplete(ts_Actor* ts, int thread) {
    PathFollower& follower = *Self(ts);
    ts_PushInt(ts, thread, follower.atEndPoint || follower.wrapped);
}

// Pushes the place on the path nearest to the floater: 0 at the start, 1 at the end; 0 without a path.
void Floater__GetPathNearestT(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
    float t = 0.0f;
    Path* path = self->path;
    if (path) t = path->GetNearestDistance(self->CActor::pos) / CPath__GetLength(path);
    ts_PushFloat(ts, thread, t);
}

void Floater__SetPathAccelerationMaximum(ts_Actor* ts, int thread) {
    CFloater* self = Self(ts);
    self->acceleration = ts_PopFloat(ts, thread);
}
}

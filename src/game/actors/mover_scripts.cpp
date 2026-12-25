// Script natives of the movers: walking, probes for walls and pits, the joystick, mounts and riders, ground, gravity and density.
#include "game/functions.h"
#include "game/actor.h"
#include "game/flags.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/inline/script_args.h"

extern "C" {
// One step away from an actor, between the path of the mover and its mate (PathFollower::boundPaths).
void Mover__FleeActor_InsidePaths(ts_Actor* ts, int thread) {
    CActor* from = ts_PopActor(ts, thread, 0);
    float speed = ts_PopFloat(ts, thread);
    CMover__FleeActor_InsidePaths(SelfMover(ts), from, speed);
}

// One step back to its path. The direction is 1 for forwards along the path, 2 for backwards, any other for the one that it
// faces. Pushes 0 while it is on the way, then 1, or 2 if it goes backwards.
void Mover__ReturnToPath(ts_Actor* ts, int thread) {
    int backwards;
    int done;
    int direction = ts_PopInt(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    CMover__ReturnToPath(SelfMover(ts), speed, direction, &backwards, &done);
    int result = 0;
    if (done) {
        result = 1;
        if (backwards) result = 2;
    }
    ts_PushInt(ts, thread, result);
}

void Mover__MoveForward(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CMover__MoveForward(SelfMover(ts), speed);
}

void Mover__MoveBackward(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    CMover__MoveBackward(SelfMover(ts), speed);
}

// Pushes a mask: bits 0 to 4 for the directions from -60 to 60 degrees that a wall, a drop, water or a surface that it
// avoids blocks, bits 5 and 6 for two corners of the box without ground below. The probes for walls ignore the given layers.
void Mover__AvoidPit(ts_Actor* ts, int thread) {
    int ignoredLayers = ts_PopInt(ts, thread);
    float drop = ts_PopFloat(ts, thread);
    float radius = ts_PopFloat(ts, thread);
    ts_PushInt(ts, thread, CMover__AvoidPit(SelfMover(ts), Flags(ignoredLayers), radius, drop));
}

// Pushes a mask: bits 16 to 20 for probes from -60 to 60 degrees that are blocked. The height is above the bottom of the box.
void Mover__AvoidObstacle(ts_Actor* ts, int thread) {
    float height = ts_PopFloat(ts, thread);
    float length = ts_PopFloat(ts, thread);
    ts_PushInt(ts, thread, CMover__AvoidObstacle(SelfMover(ts), length, height));
}

// Is there a wall in a direction, nearer than the distance?
void Mover__CheckObstacleVector(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Vec3f dir;
    PopVector(ts, thread, dir);
    if (SelfMover(ts)->CheckObstacleVector(&dir, distance)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

// Is the ground missing at a distance in a direction?
void Mover__CheckPitVector(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    Vec3f dir;
    PopVector(ts, thread, dir);
    if (SelfMover(ts)->CheckPitVector(&dir, distance)) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Mover__SetKeepAwayFromWall(ts_Actor* ts, int thread) {
    CMover* mover = SelfMover(ts);
    int keepAway = ts_PopInt(ts, thread) != 0;
    mover->keepAwayFromWall = keepAway;
}

void Mover__SetAllowDisplace(ts_Actor* ts, int thread) {
    int allow = ts_PopInt(ts, thread) != 0;
    SelfMover(ts)->allowDisplace = allow;
}

// The point one unit in front of the mover, moved sideways by the stick of its player times the scale.
void Mover__GetJoystickWorldDir(ts_Actor* ts, int thread) {
    CMover* mover = SelfMover(ts);
    float scale = ts_PopFloat(ts, thread);
    Vec3f point = mover->GetStickTarget(scale);
    PushVector(ts, thread, point);
}

void Mover__GetJoystickYDir(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, SelfMover(ts)->GetStickY());
}

void Mover__Mount(ts_Actor* ts, int thread) {
    CMover* mover = SelfMover(ts);
    CMover__Mount(mover, (CMover*)ts_PopActor(ts, thread, 1));
}

void Mover__Dismount(ts_Actor* ts, int thread) {
    CMover__Dismount(SelfMover(ts));
}

void Mover__GetMount(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, (int)(CMover*)SelfMover(ts)->mount);
}

void Mover__SetSeatOffset(ts_Actor* ts, int thread) {
    CMover* mount = PopMover(ts, thread);
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    Vec3f offset(x, y, z);
    CMover__SetSeatOffset(mount, &offset);
}

void Mover__GetRider(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, (int)(CActor*)SelfMover(ts)->rider);
}

// Pushes the heading nearest to the given one, up to 180 degrees to both sides, that is free for a length and ends above dry
// ground at most drop below.
void Mover__AdjustHeadingToAvoidObstacles(ts_Actor* ts, int thread) {
    CMover* mover = SelfMover(ts);
    float heading = ts_PopFloat(ts, thread);
    float length = ts_PopFloat(ts, thread);
    float drop = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, CMover__AdjustHeadingToAvoidObstacles(mover, heading, length, drop));
}

void Mover__NoCliffFalls(ts_Actor* ts, int thread) {
    CMover* mover = PopMover(ts, thread);
    int noFalls = ts_PopInt(ts, thread) != 0;
    mover->noCliffFalls = noFalls;
}

void Mover__SetIgnoreSupport(ts_Actor* ts, int thread) {
    CActor* support = ts_PopActor(ts, thread, 0);
    SelfMover(ts)->ignoreSupport = support;
}

void Mover__PlaneFitAlwaysVertical(ts_Actor* ts, int thread) {
    int vertical = ts_PopInt(ts, thread) != 0;
    SelfMover(ts)->planeFitAlwaysVertical = vertical;
}

void Mover__SetPositionLocked(ts_Actor* ts, int thread) {
    int locked = ts_PopInt(ts, thread) != 0;
    SelfMover(ts)->positionLocked = locked;
}

void Mover__GetPercentSubmerged(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, SelfMover(ts)->percentSubmerged);
}

void Mover__CheckOnGround(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, PopMover(ts, thread)->onGround);
}

void Mover__SetGravity(ts_Actor* ts, int thread) {
    float gravity = ts_PopFloat(ts, thread);
    SelfMover(ts)->gravity = gravity;
}

void Mover__SetGravityToMover(ts_Actor* ts, int thread) {
    float gravity = ts_PopFloat(ts, thread);
    PopMover(ts, thread)->gravity = gravity;
}

void Mover__GetGravity(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, PopMover(ts, thread)->gravity);
}

void Mover__SetDensity(ts_Actor* ts, int thread) {
    float density = ts_PopFloat(ts, thread);
    SelfMover(ts)->density = density;
}

void Mover__GetDensity(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, SelfMover(ts)->density);
}

void Mover__EnableFriction(ts_Actor* ts, int thread) {
    int enable = ts_PopInt(ts, thread) != 0;
    SelfMover(ts)->frictionEnabled = enable;
}
}

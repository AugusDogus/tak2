// Script natives that steer a mover around obstacles to a target, throw it in an arc, and set the height of the steps it climbs.
#define OWNS_801DC5B0
#include "game/functions.h"
#include "game/actor.h"
#include "game/floater.h"
#include "game/script.h"

extern "C" {
int CreateNavigator(CMover* mover) asm("CMover__EnsureNavigator");      // unless it has one
int Navigate(MoverNavigator* nav) asm("MoverNavigator__Update");
int IsCliffAhead(MoverNavigator* nav) asm("MoverNavigator__IsCliffAhead");
}

static inline CMover* Mover(ts_Actor* ts) { return (CMover*)ts->actorInfo.actor; }
static inline void PopVec(ts_Actor* ts, int thread, Vec3f& v) {
    v.z = ts_PopFloat(ts, thread);
    v.y = ts_PopFloat(ts, thread);
    v.x = ts_PopFloat(ts, thread);
}
static inline void SetTarget(MoverNavigator* nav, CActor* target) {
    nav->target = target;
    Mover__CompactStateList(nav);
}
// Mover__SetNavigateAuxIgnore needs this access for its code; SetAuxIgnore gives another order of registers.
static inline CActor*& Slot(CActor** actors, int i) { return actors[i]; }
static inline void SetAuxIgnore(MoverNavigator* nav, int i, CActor* actor) {
    nav->auxIgnore[i] = actor;
    Mover__CompactStateList(nav);
}

extern "C" {
// Sets the way that Mover__Navigate follows: to an actor, or to the point (x, z) if there is none. The animations are -1 for
// none.
void Mover__InitNavigate(ts_Actor* ts, int thread) {
    int leadTarget = ts_PopInt(ts, thread) != 0;
    int avoidObstacles = ts_PopInt(ts, thread) != 0;
    int keepDistance = ts_PopInt(ts, thread) != 0;
    int stopAtTarget = ts_PopInt(ts, thread) != 0;
    float radius = ts_PopFloat(ts, thread);
    int moveWhileTurning = ts_PopInt(ts, thread) != 0;
    int turnLeftAnim = ts_PopInt(ts, thread);
    int turnRightAnim = ts_PopInt(ts, thread);
    int moveAnim = ts_PopInt(ts, thread);
    float turnSpeed = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float x = ts_PopFloat(ts, thread);
    CActor* target = ts_PopActor(ts, thread, 1);
    CMover* mover = Mover(ts);
    CreateNavigator(mover);
    if (target)
        MoverNavigator__InitToActor(mover->navigator, target, speed, turnSpeed, moveAnim, turnRightAnim, turnLeftAnim, moveWhileTurning,
            radius, stopAtTarget, keepDistance, avoidObstacles, leadTarget);
    else
        MoverNavigator__InitToPoint(mover->navigator, x, z, speed, moveAnim, turnSpeed, turnRightAnim, turnLeftAnim, moveWhileTurning,
            radius, stopAtTarget, keepDistance, avoidObstacles, leadTarget);
}

// Sets one of the two actors besides the target that are no obstacles.
void Mover__SetNavigateAuxIgnore(ts_Actor* ts, int thread) {
    int i = ts_PopInt(ts, thread);
    CActor* actor = ts_PopActor(ts, thread, 1);
    MoverNavigator* nav = Mover(ts)->navigator;
    if (nav) {
        Slot(nav->auxIgnore, i) = actor;
        Mover__CompactStateList(nav);
    }
}

void Mover__SetNavigateCliffCheck(ts_Actor* ts, int thread) {
    int check = ts_PopInt(ts, thread) != 0;
    MoverNavigator* nav = Mover(ts)->navigator;
    if (nav) nav->cliffCheck = check;
}

void Mover__SetNavigateTargetAdjust(ts_Actor* ts, int thread) {
    Vec3f adjust;
    PopVec(ts, thread, adjust);
    MoverNavigator* nav = Mover(ts)->navigator;
    if (nav) nav->targetAdjust = adjust;
}

// One step on the way. Pushes 0 while it is under way, 1 when it has arrived, 2 when it is within the radius of the target, 3
// when it has stopped at a cliff.
void Mover__Navigate(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, Navigate(Mover(ts)->navigator));
}

// Pushes 1 if the mover can go straight to an actor, or to the point (x, z) if there is none. The probes are as long as the
// distance plus 1.25 times the radius of the mover less the given radius, but not above 4. One more actor can be ignored.
void Mover__IsPathClear(ts_Actor* ts, int thread) {
    Vec3f to;
    Vec3f* p = &to;
    CActor* ignore = ts_PopActor(ts, thread, 1);
    float radius = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    to.x = ts_PopFloat(ts, thread);
    CActor* target = ts_PopActor(ts, thread, 1);
    p->y = 0.0f;
    if (target) to = target->pos;
    CMover* mover = Mover(ts);
    CreateNavigator(mover);
    Vec3f* pos = &mover->CActor::pos;
    float length = MoverNavigator__ProbeDistance(mover, LenXZ(*pos - to), radius);
    SetTarget(mover->navigator, target);
    SetAuxIgnore(mover->navigator, 0, ignore);
    float dz = p->z - pos->z;
    float dx = to.x - pos->x;
    float heading = Atan2N(dx, dz);
    int clear = MoverNavigator__ProbeDirection(mover->navigator, heading, length, 0);
    SetTarget(mover->navigator, 0);
    mover->navigator->unk_C = 0;
    SetAuxIgnore(mover->navigator, 0, 0);
    ts_PushInt(ts, thread, clear);
}

// Always 0 while the check is off (Mover__SetNavigateCliffCheck).
void Mover__CheckForCliff(ts_Actor* ts, int thread) {
    CMover* mover = Mover(ts);
    CreateNavigator(mover);
    ts_PushInt(ts, thread, IsCliffAhead(mover->navigator));
}

// Throws the mover to a point with the given vertical speed. Pushes the time of flight in seconds.
void Mover__BallisticToTarget(ts_Actor* ts, int thread) {
    Vec3f to;
    float speedY = ts_PopFloat(ts, thread);
    PopVec(ts, thread, to);
    CMover* mover = Mover(ts);
    Vec3f* vel = &mover->vel;
    vel->Set(0.0f, speedY, 0.0f);
    BallisticPath* path = &mover->ballistic;
    MathUtil__StartBallisticPathTo(path, &mover->CActor::pos, &to, vel, 0, 0, mover->gravity);
    ts_PushFloat(ts, thread, path->duration);
}

void Mover__BallisticYVelocityToReachHeight(ts_Actor* ts, int thread) {
    float height = ts_PopFloat(ts, thread);
    ts_PushFloat(ts, thread, MathUtil__YVelocityToReachHeight(0.0f, height, Mover(ts)->gravity));
}

void Mover__IsBallisticOn(ts_Actor* ts, int thread) {
    ts_PushInt(ts, thread, Mover(ts)->ballistic.active);
}

void Mover__SetStepupHeight(ts_Actor* ts, int thread) {
    float height = ts_PopFloat(ts, thread);
    CMover__SetStepUpHeight(Mover(ts), height);
}

void Mover__MoverSetStepupHeight(ts_Actor* ts, int thread) {
    CMover* mover = (CMover*)ts_PopActor(ts, thread, 0);
    CMover__SetStepUpHeight(mover, ts_PopFloat(ts, thread));
}
}

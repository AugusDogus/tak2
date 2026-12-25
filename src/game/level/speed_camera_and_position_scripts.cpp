// Script natives for the speed of the game, the user camera, the push of the swinging block, and positions of actors.
#define OWNS_80023728
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/engine.h"
#include "game/floater.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"

static inline void SetGameSpeed(CWorld* world, float speed) {
    world->currentGameSpeed = speed;
    world->gameSpeed = speed;
}

// Changes the mode of a clock. LeaveMode and EnterMode of Clock give other code here.
static inline void SetClockMode(Clock& clock, int mode, int steps = 0) {
    switch (clock.mode) {
    case Clock::kPaused: clock.smoothDt = 0.017f; break;
    case Clock::kSlow: for (int i = 0; i < clock.steps; i++) clock.smoothDt = clock.smoothDt * 2.0f; break;
    case Clock::kFast: for (int i = 0; i < clock.steps; i++) clock.smoothDt = clock.smoothDt * 0.5f; break;
    }
    switch (mode) {
    case Clock::kNormal: clock.mode = Clock::kNormal; break;
    case Clock::kPaused: clock.mode = Clock::kPaused; clock.smoothDt = 0.0f; break;
    case Clock::kSlow: {
        clock.mode = Clock::kSlow;
        int n = clock.steps = steps;
        for (int i = 0; i < n; i++) clock.smoothDt = clock.smoothDt * 0.5f;
        break;
    }
    case Clock::kFast: {
        clock.mode = Clock::kFast;
        int n = clock.steps = steps;
        for (int i = 0; i < n; i++) clock.smoothDt = clock.smoothDt * 2.0f;
        break;
    }
    }
}

extern "C" {
extern S32 lbl_80405F88;            // state of the random numbers
extern U32 lbl_80405708;            // event groups that are told when an ignored actor is removed

// 1 to 4: a sixteenth, an eighth, a quarter, half of the normal speed; anything else is the normal speed. Does nothing
// while the clock is paused.
void SetGameTimerSpeed(ts_Actor* ts, int thread) {
    int speed = ts_PopInt(ts, thread);
    if (gTime.mode == Clock::kPaused) return;
    switch (speed) {
    case 1:
        SetClockMode(gTime, Clock::kSlow, 4);
        SetGameSpeed(gWorld, 0.0625f);
        break;
    case 2:
        SetClockMode(gTime, Clock::kSlow, 3);
        SetGameSpeed(gWorld, 0.125f);
        break;
    case 3:
        SetClockMode(gTime, Clock::kSlow, 2);
        SetGameSpeed(gWorld, 0.25f);
        break;
    case 4:
        SetClockMode(gTime, Clock::kSlow, 1);
        SetGameSpeed(gWorld, 0.5f);
        break;
    default:
        SetClockMode(gTime, Clock::kNormal);
        SetGameSpeed(gWorld, 1.0f);
        break;
    }
}

// Switches the first player to the user camera. The argument is a UserCameraMode.
void Camera__UserCamStart(ts_Actor* ts, int thread) {
    UserCamera* camera = (UserCamera*)CameraList__Find(&gCameraMgr->GetStack(), kUserCam);
    UserCamera__Start(camera, ts_PopInt(ts, thread));
}

// Returns to the camera that was used before.
void Camera__UserCamEnd() { UserCamera__End((UserCamera*)CameraList__Find(&gCameraMgr->GetStack(), kUserCam)); }

// The same two for the player whose avatar is the first argument.
void Camera__UserCamStartPlayer(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    int mode = ts_PopInt(ts, thread);
    UserCamera__Start((UserCamera*)CameraList__Find(&gCameraMgr[avatar->playerIndex].GetStack(), kUserCam), mode);
}

void Camera__UserCamEndPlayer(ts_Actor* ts, int thread) {
    CAvatar* avatar = (CAvatar*)ts_PopActor(ts, thread, 0);
    UserCamera__End((UserCamera*)CameraList__Find(&gCameraMgr[avatar->playerIndex].GetStack(), kUserCam));
}
}

static inline Vec3f* Angles(CSimple* actor) { return &actor->angles; }

// No collision of actor with other until something else is ignored.
static inline void IgnoreActor(CSimple* actor, CActor* other) {
    ActorInterface* shape = (ActorInterface*)(CollisionInterface*)other->collision;
    actor->ignoreInterface = shape;
    if (shape) {
        actor->ignoreActor = shape->ActorInterface_v05();
        CActor* ignored = actor->ignoreInterface->ActorInterface_v05();
        U32 events = lbl_80405708;
        actor->ignoredActor = ignored;
        if (events) ignored->deathEvents |= events;
    } else {
        actor->ignoreActor = 0;
        actor->ignoredActor = 0;
    }
}

extern "C" {
// The block hits an actor. Arguments: the actor, the direction of the push, whose height is not used. A breakable object
// breaks, movers and avatars fly 5 m in that direction. A sheep that the avatar holds flies 3.75 m from
// it in the direction the block faces, turned by 30 degrees to one side.
void SwingingBlock__RammedActor(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    float x = ts_PopFloat(ts, thread);
    ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    CSimple* self = (CSimple*)(CActor*)ts->actorInfo.actor;
    if (IsType(actor, kClass_Exploder)) {
        CExploder__Break(actor, &self->vel);
        return;
    }
    if (!IsType(actor, kClass_Mover) && !IsType(actor, kClass_Avatar)) return;
    Vec3f goal(x, 0.0f, z);
    Vec3f* angles = Angles(self);
    goal.Normalize();
    goal *= 5.0f;
    goal += actor->pos;
    if (IsType(actor, kClass_Mover)) {
        // Keeps the velocity of the throw, not the path.
        CMover__JumpTo((CMover*)actor, &goal, 5.0f);
        ((CMover*)actor)->ballistic.active = 0;
        return;
    }
    CAvatar* avatar = (CAvatar*)actor;
    CAvatar__JumpToWithHeight(avatar, &goal, 3.0f);
    if (AvatarModeRoam__GetStateId(avatar->modes[avatar->mode]) != AVATAR_ROAM_SHEEP) return;
    if (!avatar->held) return;
    angles = Angles(self);
    float yaw = angles->y;
    if (Rand__FloatInclusive(&lbl_80405F88) < 0.5f) yaw -= lbl_80406F88 * 30.0f;
    else yaw += lbl_80406F88 * 30.0f;
    goal.Set(sinf(yaw), 0.0f, cosf(yaw));
    goal *= 3.75f;
    goal += avatar->pos;
    IgnoreActor((CSimple*)(CActor*)avatar->held, avatar);
    CMover__JumpTo((CMover*)(CActor*)avatar->held, &goal, 8.0f);
    ((CMover*)(CActor*)avatar->held)->ballistic.active = 0;
}

void Simple__SetPosition(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    Vec3f* pos = &actor->pos;
    pos->x = ts_PopFloat(ts, thread);
    pos->y = ts_PopFloat(ts, thread);
    pos->z = ts_PopFloat(ts, thread);
    actor->Actor_v20();
    actor->Actor_v17();
}

void Simple__GetPosition(ts_Actor* ts, int thread) {
    const Vec3f& pos = ts_PopActor(ts, thread, 0)->pos;
    float x = pos.x, y = pos.y, z = pos.z;
    ts_PushFloat(ts, thread, x);
    ts_PushFloat(ts, thread, y);
    ts_PushFloat(ts, thread, z);
}
}

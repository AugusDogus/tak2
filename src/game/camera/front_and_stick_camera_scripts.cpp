// Script natives of the path camera, the front mode of the user camera, and the stick camera.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/script.h"

// Value of an argument that leaves its setting as it is.
#define KEEP -1000.0f

static inline CameraStack* PlayerCameras(CAvatar* player) { return &gCameraMgr[player->playerIndex].GetStack(); }
static inline UserCamera* FindUserCamera(CameraStack* stack) { return (UserCamera*)CameraList__Find(stack, kUserCam); }
static inline StickCamera* FindStickCamera(CameraStack* stack) { return (StickCamera*)CameraList__Find(stack, kStickCam); }

extern "C" {

// These two are for the current camera, which has to be the path camera.
void PathCamera__GetSpeed(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, ((PathCamera*)(Camera*)gCameraMgr->stack.cur)->speed);
}

void PathCamera__SetSpeed(ts_Actor* ts, int thread) {
    PathCamera* camera = (PathCamera*)(Camera*)gCameraMgr->stack.cur;
    camera->speed = ts_PopFloat(ts, thread);
}

void Camera__UserCamFrontCamSetCActor(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    UserCamera__SetFrontActor(FindUserCamera(&gCameraMgr->stack), actor);
}

void Camera__UserCamFrontCamSetAngleAndOffset(ts_Actor* ts, int thread) {
    float angle = ts_PopFloat(ts, thread);
    float offset = ts_PopFloat(ts, thread);
    UserCamera__SetFrontAngleAndOffset(FindUserCamera(&gCameraMgr->stack), offset, angle);
}

// Arguments: actor with the settings of the camera in its AI script, offset, speed, angle. -1000 keeps a value.
void Camera__UserCamFrontChangeProperties(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    float offset = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    if (offset != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraOffset", offset);
    if (speed != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraVel", speed);
    UserCamera__SetFrontAngleAndOffset(FindUserCamera(&gCameraMgr->stack), offset, angle);
}

void Camera__StickCamStart() { StickCamera__Start(FindStickCamera(&gCameraMgr->stack)); }

void Camera__StickCamEnd() { StickCamera__End(FindStickCamera(&gCameraMgr->stack)); }

// The first argument of these natives is the avatar whose camera is meant.
void Camera__StickCamSetCActorPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    CActor* target = ts_PopActor(ts, thread, 0);
    FindStickCamera(PlayerCameras(player))->target = target;
}

void Camera__StickCamSetXModelOffsetPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    float offset = ts_PopFloat(ts, thread);
    StickCamera__SetXModelOffset(FindStickCamera(PlayerCameras(player)), offset);
}

// Sets the user camera in spite of its name.
void Camera__StickCamSetAngleAndOffsetPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    float angle = ts_PopFloat(ts, thread);
    float offset = ts_PopFloat(ts, thread);
    UserCamera__SetFrontAngleAndOffset(FindUserCamera(PlayerCameras(player)), offset, angle);
}

void Camera__StickCamSetFocusAboveActor(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    float height = ts_PopFloat(ts, thread);
    StickCamera__SetFocusAboveActor(FindStickCamera(PlayerCameras(player)), height);
}

// Arguments: avatar, actor with the settings of the camera in its AI script, offset, speed, angle, x model offset,
// height, whether transitions are enabled. -1000 keeps a value.
void Camera__StickChangePropertiesPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 1);
    CActor* actor = ts_PopActor(ts, thread, 0);
    float offset = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    float xModelOffset = ts_PopFloat(ts, thread);
    float height = ts_PopFloat(ts, thread);
    int transitions = ts_PopInt(ts, thread);
    if (offset != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraOffset", offset);
    if (speed != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraVel", speed);
    if (xModelOffset != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "xModelOffset", xModelOffset);
    if (angle != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "lookAngle", angle);
    if (height != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraHeight", height);
    ts_SetVarInt(actor->ts, TS_THREAD_AI, "enableTransitions", transitions);
    StickCamera* camera = FindStickCamera(PlayerCameras(player));
    StickCamera__SetDistanceAndAngle(camera, offset, angle);
    StickCamera__SetXModelOffset(camera, xModelOffset);
}
}

// Script natives of the path camera, the front mode of the user camera, and the stick camera.
#define OWNS_800278C0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/script.h"

// Value of an argument that leaves its setting as it is.
#define KEEP -1000.0f

static inline CameraStack* PlayerCameras(CAvatar* player) { return &gCameraMgr[player->playerIndex].GetStack(); }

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
    UserCamera__SetFrontActor(CameraList__Find(&gCameraMgr->stack, kUserCam), actor);
}

void Camera__UserCamFrontCamSetAngleAndOffset(ts_Actor* ts, int thread) {
    float angle = ts_PopFloat(ts, thread);
    float offset = ts_PopFloat(ts, thread);
    UserCamera__SetFrontAngleAndOffset(CameraList__Find(&gCameraMgr->stack, kUserCam), offset, angle);
}

// Arguments: actor with the settings of the camera in its AI script, offset, speed, angle. -1000 keeps a value.
void Camera__UserCamFrontChangeProperties(ts_Actor* ts, int thread) {
    CActor* actor = ts_PopActor(ts, thread, 0);
    float offset = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    float angle = ts_PopFloat(ts, thread);
    if (offset != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraOffset", offset);
    if (speed != KEEP) ts_SetVarFloat(actor->ts, TS_THREAD_AI, "cameraVel", speed);
    UserCamera__SetFrontAngleAndOffset(CameraList__Find(&gCameraMgr->stack, kUserCam), offset, angle);
}

void Camera__StickCamStart() { StickCamera__Start(CameraList__Find(&gCameraMgr->stack, kStickCam)); }

void Camera__StickCamEnd() { StickCamera__End(CameraList__Find(&gCameraMgr->stack, kStickCam)); }

// The first argument of these natives is the avatar whose camera is meant.
void Camera__StickCamSetCActorPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    CActor* target = ts_PopActor(ts, thread, 0);
    ((StickCamera*)CameraList__Find(PlayerCameras(player), kStickCam))->target = target;
}

void Camera__StickCamSetXModelOffsetPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    float offset = ts_PopFloat(ts, thread);
    StickCamera__SetXModelOffset(CameraList__Find(PlayerCameras(player), kStickCam), offset);
}

// Sets the user camera in spite of its name.
void Camera__StickCamSetAngleAndOffsetPlayer(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    float angle = ts_PopFloat(ts, thread);
    float offset = ts_PopFloat(ts, thread);
    UserCamera__SetFrontAngleAndOffset(CameraList__Find(PlayerCameras(player), kUserCam), offset, angle);
}

void Camera__StickCamSetFocusAboveActor(ts_Actor* ts, int thread) {
    CAvatar* player = (CAvatar*)ts_PopActor(ts, thread, 0);
    float height = ts_PopFloat(ts, thread);
    StickCamera__SetFocusAboveActor(CameraList__Find(PlayerCameras(player), kStickCam), height);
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
    char* camera = CameraList__Find(PlayerCameras(player), kStickCam);
    StickCamera__SetDistanceAndAngle(camera, offset, angle);
    StickCamera__SetXModelOffset(camera, xModelOffset);
}
}

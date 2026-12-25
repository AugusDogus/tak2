// Script natives of the cameras: shake, cuts, the follow camera, smooth moves, player input and field of view.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/camera.h"
#include "game/script.h"
#include "game/world.h"

static inline FollowCamera* GetFollowCamera() { return (FollowCamera*)CameraStack__Find(&gCameraMgr->stack, kFollowCam); }
static inline UserCamera* GetUserCamera() { return (UserCamera*)CameraStack__Find(&gCameraMgr->stack, kUserCam); }

static inline void PushVector(ts_Actor* ts, int thread, const Vec3f* v) {
    ts_PushFloat(ts, thread, v->x);
    ts_PushFloat(ts, thread, v->y);
    ts_PushFloat(ts, thread, v->z);
}

static S32 followCamVolumes = 0;      // attribute volumes of the follow camera the player is in

extern "C" {

// Arguments: least duration in seconds, amplitude, speed.
void Camera__Shake(ts_Actor* ts, int thread) {
    float time = ts_PopFloat(ts, thread);
    float amplitude = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    CCameraMgr__StartShake(gCameraMgr, time, amplitude, speed);
}

// Shakes until Camera__StopShake.
void Camera__StartShake_800170AC(ts_Actor* ts, int thread) {
    float amplitude = ts_PopFloat(ts, thread);
    float speed = ts_PopFloat(ts, thread);
    CCameraMgr__StartEndlessShake(gCameraMgr, amplitude, speed);
}

void Camera__StopShake() { CCameraMgr__FadeOutShake(gCameraMgr); }

// Arguments: on (1), actor to look at on the way, actor to look at after the end, speed (negative: minus the seconds for the whole path),
// name of the path, blend time for the way back. Switches to the path camera or back to the one before it.
void Camera__PathCut(ts_Actor* ts, int thread) {
    static S32 cameraBefore;      // to return to
    ts_Actor* look = 0;
    int on = ts_PopInt(ts, thread) == 1;
    CActor* lookActor = ts_PopActor(ts, thread, 1);
    ts_Actor* target = 0;
    CActor* targetActor = ts_PopActor(ts, thread, 1);
    float speed = ts_PopFloat(ts, thread);
    int owned;
    char* pathName = ts_PopString(ts, thread, &owned);
    float blendTime = ts_PopFloat(ts, thread);
    if (lookActor) look = lookActor->ts;
    if (targetActor) target = targetActor->ts;
    CCameraMgr* mgr = gCameraMgr;
    if (on && cameraBefore != kPathCam) {
        if (mgr->stack.CurrentId() != kPathCam) {
            CameraStack* stack = &mgr->stack;
            cameraBefore = stack->CurrentId();
            if (gWorld->GetPlayer(0)->mode == AVATAR_MODE_ROAM) {
                if (AvatarModeRoam__GetStateId((AvatarModeRoam*)gWorld->GetPlayer(0)->CurrentMode()) == AVATAR_ROAM_FLEA) cameraBefore = kFollowCam;
            }
            CCameraMgr__SetBlendTime(mgr, 1.0f);
            mgr->CutTo(kPathCam);
            PathCamera* camera = (PathCamera*)stack->cur;
            PathCamera__SetPath(camera, pathName);
            camera->look = look;
            camera->target = target;
            if (!(speed >= 0.0f)) speed = CPath__GetLength(camera->path) / -speed;
            camera->speed = speed;
            CWorld__SetPlayerControl(gWorld, 0);
            gWorld->inputDisabled = 1;
        }
    } else {
        if (!(blendTime > 0.0f)) {
            CCameraMgr__SetBlendTime(mgr, 0.01f);
        } else {
            mgr->blending = 1;
            mgr->blendOnce = 1;
            CCameraMgr__SetBlendTime(mgr, blendTime);
        }
        mgr->CutTo(cameraBefore);
        CWorld* world = gWorld;
        world->inputDisabled = 0;
        CWorld__SetPlayerControl(world, 1);
    }
    if (owned && pathName) delete[] pathName;
}

void Camera__SetPathCamHeight(ts_Actor* ts, int thread) {
    float height = ts_PopFloat(ts, thread);
    CCameraMgr* mgr = gCameraMgr;
    if (mgr->stack.CurrentId() == kPathCam) ((PathCamera*)mgr->stack.cur)->height = height;
}

void Camera__PathActive(ts_Actor* ts, int thread) {
    CCameraMgr* mgr = gCameraMgr;
    int active = 0;
    if (mgr->stack.CurrentId() == kPathCam) active = ((PathCamera*)mgr->stack.cur)->active;
    ts_PushInt(ts, thread, active);
}

// Arguments: on, point to look from. Looks at the actor of the script, or goes back to the camera before the cut.
// Returns the first argument.
void Camera__Cut(ts_Actor* ts, int thread) {
    static S32 cameraBefore;
    CActor* self = ts->actorInfo.actor;
    int on = ts_PopInt(ts, thread);
    Vec3f* eye = (Vec3f*)ts_PopInt(ts, thread);
    CCameraMgr* mgr = gCameraMgr;
    if (on && cameraBefore != kGeneralCam) {
        cameraBefore = mgr->stack.CurrentId();
        CameraStack* stack = &mgr->stack;
        CCameraMgr__SetBlendTime(mgr, 1.0f);
        mgr->CutTo(kGeneralCam);
        GeneralCamera* camera = (GeneralCamera*)stack->cur;
        GeneralCamera__SetLook(camera, self->pos);
        GeneralCamera__SetEye(camera, *eye);
        CWorld__SetPlayerControl(gWorld, 0);
    } else {
        CCameraMgr__SetBlendTime(mgr, 1.0f);
        mgr->CutTo(cameraBefore);
        CWorld__SetPlayerControl(gWorld, 1);
    }
    ts_PushInt(ts, thread, on);
}

// Arguments: on, point to look from, actor to look at, whether to switch the player's control off and on (1).
void Camera__CutTarget(ts_Actor* ts, int thread) {
    static S32 cameraBefore;      // not used
    int on = ts_PopInt(ts, thread);
    Vec3f* eye = (Vec3f*)ts_PopInt(ts, thread);
    CActor* target = ts_PopActor(ts, thread, 0);
    int switchControl = ts_PopInt(ts, thread) == 1;
    UserCamera* camera = GetUserCamera();
    if (on) {
        UserCamera__Start(camera, kUserCamMove);
        UserCamera__MoveEyeTo(camera, eye);
        UserCamera__MoveLookTo(camera, &target->pos);
        if (switchControl) CWorld__SetPlayerControl(gWorld, 0);
    } else {
        UserCamera__End(camera);
        if (switchControl) CWorld__SetPlayerControl(gWorld, 1);
    }
}

void Camera__GetFollowCamDist(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, GetFollowCamera()->defaultDistance); }

void Camera__SetFollowCamDist(ts_Actor* ts, int thread) {
    float distance = ts_PopFloat(ts, thread);
    FollowCamera* camera = GetFollowCamera();
    FollowCamera__SetDistance(camera, 0, distance, 3.39e+38f);
    FollowCamera__SlowDown(camera, 1);
}

void Camera__GetFollowCamHeight(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, GetFollowCamera()->defaultHeight); }

void Camera__SetFollowCamHeight(ts_Actor* ts, int thread) {
    float height = ts_PopFloat(ts, thread);
    FollowCamera* camera = GetFollowCamera();
    FollowCamera__SetHeight(camera, 0, height);
    FollowCamera__SlowDown(camera, 1);
}

void Camera__GetFollowCamFocusHeight(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, GetFollowCamera()->defaultFocalHeight);
}

void Camera__SetFollowCamFocusHeight(ts_Actor* ts, int thread) {
    float height = ts_PopFloat(ts, thread);
    FollowCamera* camera = GetFollowCamera();
    FollowCamera__SetFocalHeight(camera, 0, height);
    FollowCamera__SlowDown(camera, 1);
}

// Moves the eye and restarts the camera from there.
void Camera__SetFollowCamPos(ts_Actor* ts, int thread) {
    Vec3f pos;
    Vec3f* p = &pos;
    p->x = ts_PopFloat(ts, thread);
    p->y = ts_PopFloat(ts, thread);
    p->z = ts_PopFloat(ts, thread);
    FollowCamera* camera = GetFollowCamera();
    camera->eye = *p;
    Vec3f focus;
    FollowCamera__ComputeFocus(camera, &focus, 0.0f, 1);
}

void Camera__GetFollowCamPos(ts_Actor* ts, int thread) {
    Vec3f eye = GetFollowCamera()->eye;
    PushVector(ts, thread, &eye);
}

void Camera__GetFollowCamLook(ts_Actor* ts, int thread) {
    Vec3f focus = GetFollowCamera()->focus;
    PushVector(ts, thread, &focus);
}

void Camera__GetCurrentCamPos(ts_Actor* ts, int thread) {
    Vec3f pos = gWorld->cameraMgrs[0].pos;
    PushVector(ts, thread, &pos);
}

// The point ten metres in front of the camera.
void Camera__GetCurrentCamLook(ts_Actor* ts, int thread) {
    CWorld* world = gWorld;
    Vec3f look;
    Vec3f* p = &look;
    Vec3f back = world->cameraMgrs[0].rot.Fwd();
    look = world->cameraMgrs[0].pos + back * -10.0f;
    PushVector(ts, thread, p);
}

void Camera__FollowCamReset() { FollowCamera__Reset(GetFollowCamera()); }

// Adds the argument to the number of attribute volumes the player is in, 0 resets it. Returns the number.
void Camera__InFollowCamAttribVolume(ts_Actor* ts, int thread) {
    int change = ts_PopInt(ts, thread);
    if (!change) followCamVolumes = 0;
    else followCamVolumes += change;
    ts_PushInt(ts, thread, followCamVolumes);
}

void Camera__SetTransitionTime(ts_Actor* ts, int thread) {
    float time = ts_PopFloat(ts, thread);
    CCameraMgr__SetBlendTime(gCameraMgr, time);
}

void Camera__EnableTransitions(ts_Actor* ts, int thread) {
    int on = ts_PopInt(ts, thread) ? 1 : 0;
    gCameraMgr->blending = on;
}

// Sets a member of the second player's camera that nothing reads.
void Camera__UserCamSetTargetActor(ts_Actor* ts, int thread) {
    gWorld->userCameras[1].targetActor = ts_PopActor(ts, thread, 0);
}

void Camera__SmoothBegin() {
    UserCamera__Start(GetUserCamera(), kUserCamSmooth);
    gCameraMgr->blending = 0;
}

void Camera__SmoothEnd() {
    UserCamera__End(GetUserCamera());
    gCameraMgr->blending = 0;
}

// Arguments: x, y, z, time.
void Camera__SmoothToPosition(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float time = ts_PopFloat(ts, thread);
    UserCamera* camera = GetUserCamera();
    Vec3f eye(x, y, z);
    UserCamera__SmoothEyeTo(camera, eye, time);
}

// Arguments: x, y, z, time.
void Camera__SmoothToLook(ts_Actor* ts, int thread) {
    float x = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float z = ts_PopFloat(ts, thread);
    float time = ts_PopFloat(ts, thread);
    UserCamera* camera = GetUserCamera();
    Vec3f look(x, y, z);
    UserCamera__SmoothLookTo(camera, look, time);
}

// Arguments: position, point to look at, time.
void Camera__SmoothTo(ts_Actor* ts, int thread) {
    float eyeX = ts_PopFloat(ts, thread);
    float eyeY = ts_PopFloat(ts, thread);
    float eyeZ = ts_PopFloat(ts, thread);
    float lookX = ts_PopFloat(ts, thread);
    float lookY = ts_PopFloat(ts, thread);
    float lookZ = ts_PopFloat(ts, thread);
    float time = ts_PopFloat(ts, thread);
    UserCamera* camera = GetUserCamera();
    Vec3f eye(eyeX, eyeY, eyeZ);
    UserCamera__SmoothEyeTo(camera, eye, time);
    Vec3f look(lookX, lookY, lookZ);
    UserCamera__SmoothLookTo(camera, look, time);
}

void Camera__SmoothGetPosition(ts_Actor* ts, int thread) {
    Vec3f eye = UserCamera__GetEye(GetUserCamera());
    PushVector(ts, thread, &eye);
}

void Camera__SmoothGetLook(ts_Actor* ts, int thread) {
    Vec3f look = UserCamera__GetLook(GetUserCamera());
    PushVector(ts, thread, &look);
}

// Also tells the animation script of the player that a roll hit a wall.
void Camera__DisableUserInput() {
    CWorld__SetPlayerControl(gWorld, 0);
    CAvatar* avatar = gWorld->GetPlayer(0);
    if (avatar) CActor__SetAnimScriptVarInt(avatar, "rollHitWall", 1, 0);
}

void Camera__EnableUserInput() { CWorld__SetPlayerControl(gWorld, 1); }

void Camera__DisableUserInputMaster() {
    CWorld__SetPlayerControl(gWorld, 0);
    CAvatar* avatar = gWorld->GetPlayer(0);
    if (avatar) CActor__SetAnimScriptVarInt(avatar, "rollHitWall", 1, 0);
    gWorld->inputDisabled = 1;
}

void Camera__EnableUserInputMaster() {
    CWorld* world = gWorld;
    world->inputDisabled = 0;
    CWorld__SetPlayerControl(world, 1);
}

void Camera__AreControlsActive(ts_Actor* ts, int thread) { ts_PushInt(ts, thread, CWorld__IsAnyPlayerControlled(gWorld)); }

void Camera__EnableCamInput() {
    AvatarInput* input = gWorld->GetPlayer(0)->input;
    int on = 0;
    if (input->pad) on = 1;
    input->cameraEnabled = on;
}

// In radians, 0 when another camera is current.
void Camera__GetFollowCamHeading(ts_Actor* ts, int thread) {
    float heading = 0.0f;
    CameraStack* stack = &gCameraMgr->stack;
    FollowCamera* camera = (FollowCamera*)CameraStack__Find(stack, kFollowCam);
    if (stack->CurrentId() == kFollowCam) heading = FollowCamera__GetHeadingRadians(camera);
    ts_PushFloat(ts, thread, heading);
}

void Camera__IsFollowCam(ts_Actor* ts, int thread) {
    if (gCameraMgr->stack.CurrentId() == kFollowCam) ts_PushInt(ts, thread, 1);
    else ts_PushInt(ts, thread, 0);
}

void Camera__GetFOV(ts_Actor* ts, int thread) {
    ts_PushFloat(ts, thread, ((Scene*)SceneMgr__FindSceneByType(kSceneScreen))->view.fov);
}

// Sets the field of view, in degrees, of every scene that is drawn to the screen.
void Camera__SetFOV(ts_Actor* ts, int thread) {
    float fov = ts_PopFloat(ts, thread);
    for (Scene* scene = (Scene*)SceneMgr__FindSceneByType(kSceneScreen); scene;
         scene = (Scene*)SceneMgr__FindSceneInListByType(scene, kSceneScreen)) {
        scene->view.SetFov(fov);
    }
    Gfx__SetFov(fov);
}
}

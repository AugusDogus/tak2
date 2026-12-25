// The roam state of an avatar that a trampoline or a catapult throws: how it begins and ends.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/camera.h"
#include "game/level.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"
#include "math/geom.h"

// AvatarRoamTrampoline::step at the start.
enum {
    STEP_NONE = 0,
    STEP_BOUNCE = 1,
    STEP_LAUNCH = 2,                    // gets ready to be thrown by a catapult
    STEP_LEAVE_A = 3,                   // leaves the pad turned by -45 degrees
    STEP_LEAVE_B = 4                    // by 45 degrees
};

// Animations of the avatar.
enum {
    ANIM_STAND = 0x100,
    ANIM_LAUNCH = 0x4600,
    ANIM_LEAVE_A = 0x4700,
    ANIM_LEAVE_B = 0x4701
};

AvatarRoamTrampoline::AvatarRoamTrampoline(CAvatar* avatar, AvatarModeRoam* mode) : AvatarRoamState(avatar, mode)
{
    pad = 0;
    step = STEP_NONE;
    savedCameraDistance = 0.5f;
}

static inline int WearsGuise(AvatarInventory* inventory)
{
    int wears = 1;
    if (inventory->guise == 0) wears = 0;
    return wears;
}
static inline CSimple* Pad(AvatarRoamTrampoline* self) { return (CSimple*)(CActor*)self->pad; }

// Any guise ends. In a catapult the follow camera is reset to look the way it did, but at least 30 degrees off the heading of the
// catapult, which the avatar takes over after that.
// The first use of a catapult with flag 0x100 in Wetstone Lake plays the cutscene brcatap instead.
void AvatarRoamTrampoline::Begin()
{
    CAvatar__SetInputMap(avatar, 0);
    ZeroVec(avatar->vel);
    unk_118 = 0;
    timer = 0.0f;
    AvatarInventory* inventory = avatar->inventory;
    if (WearsGuise(inventory)) AvatarInventory__UseItem(inventory, inventory->guise, 0, 1.0f);
    int started = 0;
    switch (step) {
    case STEP_BOUNCE:
        CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
        break;
    case STEP_LAUNCH: {
        if (gGame->setup.level == LEVEL_ST1D1 && (pad->ts->scriptFlags & 0x100)
            && CPersistentData__GetInt((char*)&gGame->persistentData, "cutCATAP") != 1) {
            CPersistentData__SetInt(&gGame->persistentData, "cutCATAP", 1);
            CutscenePlayer__Play((char*)(CutscenePlayer*)gGame->cutscenePlayer, "brcatap", 0, 0, 1);
            step = STEP_NONE;
            break;
        }
        CAvatar__StartAnimation(avatar, ANIM_LAUNCH, 1, 1, 0, 1);
        started = 1;
        ShadowMgr__SetInstanceShadowEnabled(avatar->ts, 0);
        CCameraMgr* camera = avatar->camera;
        float yaw = Atan2(-camera->rot.m[6], -camera->rot.m[8]);
        float off = WrapPi(Pad(this)->angles.y - yaw);
        if (Abs(off) < Rad(30.0f)) {
            float base = Pad(this)->angles.y;
            float to;
            if (off > 0.0f) to = base + Rad(30.0f);
            else to = base + Rad(-30.0f);
            yaw = to;
        }
        avatar->yaw = yaw;
        avatar->camera->SetMode(kFollowCam);
        FollowCamera__Reset((FollowCamera*)CameraList__Find(&avatar->camera->stack, kFollowCam));
        break;
    }
    case STEP_LEAVE_A:
        CAvatar__StartAnimation(avatar, ANIM_LEAVE_A, 1, 1, 0, 1);
        started = 1;
        ShadowMgr__SetInstanceShadowEnabled(avatar->ts, 0);
        break;
    case STEP_LEAVE_B:
        CAvatar__StartAnimation(avatar, ANIM_LEAVE_B, 1, 1, 0, 1);
        started = 1;
        ShadowMgr__SetInstanceShadowEnabled(avatar->ts, 0);
        break;
    }
    if (started) {
        mode->speedMode = 5;
        mode->yawMode = 4;
        avatar->CActor::pos = pad->pos;
        mode->groundPos = avatar->CActor::pos;
        avatar->yaw = Pad(this)->angles.y;
        ZeroVec(avatar->vel);
        ZeroVec(avatar->angVel);
    }
}

void AvatarRoamTrampoline::End()
{
    pad = 0;
    ShadowMgr__SetInstanceShadowEnabled(avatar->ts, 1);
}

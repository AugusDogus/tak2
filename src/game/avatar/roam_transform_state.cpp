// AvatarRoamTransform, the state in which the avatar changes into another form, and the animation ids of the animal models.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"
#include "game/inline/avatar_helpers.h"

// Animations of the avatar that this state starts.
enum {
    ANIM_TRANSFORM = 0xF000,
    ANIM_TRANSFORM_LANDED = 0xF100
};

AvatarRoamTransform::AvatarRoamTransform(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onStick(this, &AvatarRoamTransform::OnStick),
      onButton(this, &AvatarRoamTransform::OnButton)
{
    shownGuise = -1;
}

void AvatarRoamTransform::Init()
{
    AvatarInputMap* map = &inputs;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onButton;
    map->stick = &onStick;
}

void AvatarRoamTransform::TuningChanged() {}

// The A button: goes on with the second animation once the avatar is on the ground.
void AvatarRoamTransform::OnButton()
{
    if (AvatarGetScriptVarInt((CAvatar*)avatar, "onGround", 0)) {
        CAvatar__StartAnimation(avatar, ANIM_TRANSFORM_LANDED, 1, 1, 0, 1);
        CActor__SetAnimScriptVarInt((CAvatar*)avatar, "onGround", 0, 0);
    }
}

void AvatarRoamTransform::Begin()
{
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Upright);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    CAvatar__SetInputMap(avatar, &inputs);
    shownGuise = -1;
    LazyValueBase* control = avatar->control;
    S32 on = 1;
    control->Set(&on);
}

// Starts the animation, the effect and the sound when the guise has changed.
void AvatarRoamTransform::BeginStep()
{
    if (avatar->inventory->guise != shownGuise) {
        CAvatar__StartAnimation(avatar, ANIM_TRANSFORM, 1, 1, 0, 1);
        shownGuise = avatar->inventory->guise;
        startTime = gTime.prevTime;
        ParticleEffect__Spawn("transform", &avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx__Play3DAtPos("transform", &avatar->CActor::pos, 0);
    }
    AvatarModeRoam__BeginStep(mode);
}

void AvatarRoamTransform::AfterSteps() { AvatarModeRoam__AfterSteps(mode); }
void AvatarRoamTransform::End() {}
void AvatarRoamTransform::FollowSupport() {}

// Stick handler: moves with at most 5 units per second.
void AvatarRoamTransform::OnStick(float x, float y) { AvatarRoamState__SteerFromStick(this, x, y, 5.0f); }

// The next three are in the table of guises, for the chicken, the rhino and the sheep. They turn an animation of the
// avatar into the one of the animal, -1 if it has none.
int Guise__MapChickenAnimation(int animation)
{
    switch (animation) {
    case ANIM_TRANSFORM: return 0xA00;
    case ANIM_TRANSFORM_LANDED: return 0xB00;
    case 0x1400: return 0xC00;
    case 0: return 0xD00;
    case 0x100:
    case 0x102:
    case 0x200:
    case 0x300:
    case 0x1900:
    case 0x1C00:
    case 0x2100: return -1;
    }
    return -1;
}

int Guise__MapRhinoAnimation(int animation)
{
    switch (animation) {
    case ANIM_TRANSFORM: return 0xC00;
    case ANIM_TRANSFORM_LANDED: return 0xD00;
    case 0x1400: return 0xE00;
    case 0: return 0x1000;
    case 0x100:
    case 0x102:
    case 0x200:
    case 0x300:
    case 0x1900:
    case 0x1C00:
    case 0x2100: return -1;
    }
    return -1;
}

int Guise__MapSheepAnimation(int animation)
{
    switch (animation) {
    case ANIM_TRANSFORM: return 0x1400;
    case ANIM_TRANSFORM_LANDED: return 0x1500;
    case 0x1400: return 0x1600;
    case 0:
    case 0x100:
    case 0x102:
    case 0x200:
    case 0x300:
    case 0x1900:
    case 0x1C00:
    case 0x2100: return -1;
    }
    return -1;
}

int AvatarRoamTransform::GetSaveSize() { return 0; }
int AvatarRoamTransform::Save(void* data, int save) { return AvatarRoamTransform::GetSaveSize(); }

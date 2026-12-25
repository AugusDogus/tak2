// AvatarRoamTransform, the state in which the avatar changes into another form, and the animation ids of the animal models.
#define OWNS_8013C9B0
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/engine.h"

// Animations of the avatar that this state starts (descriptive names).
enum {
    kAnimTransform = 0xF000,
    kAnimTransformLanded = 0xF100
};

extern "C" {
void AvatarRoamState__SteerFromStick(AvatarRoamState* self, float x, float y, float maxSpeed);
void AvatarRoamTuning__SetForm(AvatarRoamTuning* self, AvatarRoamForm* form);
void AvatarRoamTuning__SetAir(AvatarRoamTuning* self, AvatarAirTuning* air);
}

extern template struct FunctorA<AvatarRoamTransform>;
extern template struct FunctorB<AvatarRoamTransform>;

AvatarRoamTransform::AvatarRoamTransform(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamTransform::On_8013E82C),
      on_120(this, &AvatarRoamTransform::On_8013E620)
{
    step = -1;
}

void AvatarRoamTransform::Init()
{
    AvatarInputMap* map = &inputs;
    map->handlers[4][0] = &on_120;
    map->stick = &on_110;
}

void AvatarRoamTransform::TuningChanged() {}

// Handler for pressing input 4: once the avatar is on the ground.
extern "C" void AvatarRoamTransform__OnButton(AvatarRoamTransform* self)
{
    if (AvatarGetScriptVarInt((char*)(CAvatar*)self->avatar, "onGround", 0)) {
        CAvatar__StartAnimation(self->avatar, kAnimTransformLanded, 1, 1, 0, 1);
        CActor__SetAnimScriptVarInt((char*)(CAvatar*)self->avatar, "onGround", 0, 0);
    }
}

void AvatarRoamTransform::Begin()
{
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Upright);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    CAvatar__SetInputMap(avatar, &inputs);
    step = -1;
    LazyValueBase* control = avatar->control;
    S32 on = 1;
    control->Set(&on);
}

// Starts the animation, the effect and the sound when the guise has changed.
void AvatarRoamTransform::BeginStep(F32 dt)
{
    if (avatar->inventory->guise != step) {
        CAvatar__StartAnimation(avatar, kAnimTransform, 1, 1, 0, 1);
        step = avatar->inventory->guise;
        time = gTime.prevTime;
        ParticleEffect__Spawn("transform", &avatar->CActor::pos, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
        Sfx__Play3DAtPos("transform", &avatar->CActor::pos, 0);
    }
    AvatarModeRoam__BeginStep((char*)(AvatarModeRoam*)mode);
}

void AvatarRoamTransform::AfterSteps() { AvatarModeRoam__AfterSteps(mode); }
void AvatarRoamTransform::End() {}
void AvatarRoamTransform::AvatarState_v13() {}

extern "C" {
// Stick handler: moves with at most 5 units per second.
void AvatarRoamTransform__OnStick(AvatarRoamTransform* self, float x, float y) { AvatarRoamState__SteerFromStick(self, x, y, 5.0f); }

// The next three are in the table of guises, for the chicken, the rhino and the sheep. They turn an animation of the
// avatar into the one of the animal, -1 if it has none.
int Guise__MapChickenAnimation(int animation)
{
    switch (animation) {
    case kAnimTransform: return 0xA00;
    case kAnimTransformLanded: return 0xB00;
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
    case kAnimTransform: return 0xC00;
    case kAnimTransformLanded: return 0xD00;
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
    case kAnimTransform: return 0x1400;
    case kAnimTransformLanded: return 0x1500;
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
}

int AvatarRoamTransform::GetSaveSize() { return 0; }
int AvatarRoamTransform::Save(void* data, int save) { return AvatarRoamTransform::GetSaveSize(); }

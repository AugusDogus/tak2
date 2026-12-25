// AvatarRoamWeb, the avatar on a spider web: it bounces on the web like on a trampoline, higher while the jump button is held.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"
#include "game/inline/avatar_helpers.h"

// AvatarRoamWeb::flags, also the first word of the saved state.
struct WebFlags {
    U32 jumpHeld : 1;
    U32 rest : 31;
};
enum { WEB_JUMP_HELD = 0x80000000 };

// onButtonPressed and onButtonReleased set and clear the flag of the button.
AvatarRoamWeb::AvatarRoamWeb(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onButtonPressed(this, &AvatarRoamWeb::ButtonPressed),
      onButtonReleased(this, &AvatarRoamWeb::ButtonReleased)
{
}

void AvatarRoamWeb::Init()
{
    AvatarInputMap* map = &inputs;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onButtonPressed;
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_RELEASED] = &onButtonReleased;
    map->stick = &onStick;
}

// The web is the trampoline that the avatar stands on, 0 for none.
static inline void FindWeb(AvatarRoamWeb* self)
{
    CActor* ground = self->mode->ground;
    if (ground && IsType(ground, kClass_Trampoline)) self->web = ground;
    else self->web = 0;
}

void AvatarRoamWeb::Begin()
{
    CAvatar__SetInputMap(avatar, &inputs);
    if (CAvatar__IsInputHeld(avatar, AVATAR_INPUT_A)) flags |= WEB_JUMP_HELD;
    else flags &= ~WEB_JUMP_HELD;
    CAvatar__StartAnimation(avatar, ANIM_STAND, 1, 1, 0, 1);
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Upright);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    FindWeb(this);
}

void AvatarRoamWeb::End() { Sfx__Play3DDefault("web_jump", avatar, 0); }

void AvatarRoamWeb::Think()
{
    mode->StartStandard();
    AvatarModeRoam__UpdateScriptLimits(mode);
    AvatarRoamWeb__UpdateJumpScale(this);
}

void AvatarRoamWeb::BeginStep(F32 dt)
{
    FindWeb(this);
    AvatarRoamWeb__UpdateJumpScale(this);
    AvatarModeRoam__BeginStep(mode);
}

// In the air: if the web has a target the avatar is sent there.
void AvatarRoamWeb::EndStep(F32 dt)
{
    if (!mode->onGround && web) {
        Vec3f target;
        F32 unused;     // only takes room on the stack
        F32 minHeight, maxSpeed, maxMiss;
        if (CTrampoline__GetTarget((CTrampoline*)(CActor*)web, &target, &minHeight, &maxSpeed, &maxMiss))
            AvatarModeRoam__StartGoTo(mode, &target, minHeight, maxSpeed, maxMiss);
    }
    AvatarModeRoam__EndStep(mode, dt);
}

// Moves the bottom of the box to the position of the avatar, as far as the smallest box of the body allows.
void AvatarRoamWeb::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    CAvatar__SetBoundsMinY(avatar, 0.0f);
    avatar->OnMoved();
}

extern "C" {
// Sets how high the web throws the avatar: with the button TrampJumpScale, else a part of TrampRoamScale that grows with the
// walking speed up to TrampRoamSpeedLimit.
void AvatarRoamWeb__UpdateJumpScale(AvatarRoamWeb* self)
{
    CTrampoline* web = (CTrampoline*)(CActor*)self->web;
    if (!web) return;
    if (self->flags & WEB_JUMP_HELD) {
        web->jumpScale = self->mode->tuning.form->TrampJumpScale;
        return;
    }
    float speed = AvatarGetScriptVarFloat(self->avatar, "longitudinalSpeed", 0);
    float full = 1.0f;
    AvatarRoamForm* form = self->mode->tuning.form;
    speed = speed / form->TrampRoamSpeedLimit;
    if (speed > full) speed = full;
    ((CTrampoline*)(CActor*)self->web)->jumpScale = speed * form->TrampRoamScale;
}
}

int AvatarRoamWeb::GetSaveSize() { return 16; }

int AvatarRoamWeb::Save(void* data, int save)
{
    WebFlags* record = (WebFlags*)data;
    WebFlags* now = (WebFlags*)&flags;
    if (save) {
        record->jumpHeld = now->jumpHeld;
    } else {
        now->jumpHeld = record->jumpHeld;
        Begin();
    }
    return AvatarRoamWeb::GetSaveSize();
}

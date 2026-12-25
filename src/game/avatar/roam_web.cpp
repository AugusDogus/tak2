// AvatarRoamWeb, the avatar on a spider web: it bounces on the web like on a trampoline, higher while the jump button is held.
#define OWNS_8014C7B8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/devices.h"

extern template struct FunctorA<AvatarRoamWeb>;

enum { INPUT_JUMP = 4 };                                // a row of AvatarInputMap::handlers
enum { INPUT_PRESSED = 0, INPUT_RELEASED = 1 };
enum { ANIM_WEB = 0x100 };

// AvatarRoamWeb::flags, also the first word of the saved state.
struct WebFlags {
    U32 jumpHeld : 1;
    U32 rest : 31;
};
enum { WEB_JUMP_HELD = 0x80000000 };

extern "C" {
void AvatarRoamWeb__UpdateJumpScale(AvatarRoamWeb* self);
int PlaySoundOn(const char* name, CActor* actor, int) asm("Sfx__Play3DDefault");
float GetScriptVarFloat(CAvatar* avatar, const char* name, int thread) asm("AvatarGetScriptVarFloat");
}

// on_110 and on_120 set and clear the flag of the button.
AvatarRoamWeb::AvatarRoamWeb(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamWeb::On_8018277C),
      on_120(this, &AvatarRoamWeb::On_8018278C)
{
}

void AvatarRoamWeb::Init()
{
    AvatarInputMap* map = &inputs;
    map->handlers[INPUT_JUMP][INPUT_PRESSED] = &on_110;
    map->handlers[INPUT_JUMP][INPUT_RELEASED] = &on_120;
    map->stick = &on_F4;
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
    if (CAvatar__IsInputHeld((char*)avatar, INPUT_JUMP)) flags |= WEB_JUMP_HELD;
    else flags &= ~WEB_JUMP_HELD;
    CAvatar__StartAnimation(avatar, ANIM_WEB, 1, 1, 0, 1);
    AvatarRoamTuning__SetForm((char*)&mode->tuning, (char*)&mode->tuning.Upright);
    AvatarRoamTuning__SetAir((char*)&mode->tuning, (char*)&mode->tuning.StandardAir);
    FindWeb(this);
}

void AvatarRoamWeb::End() { PlaySoundOn("web_jump", avatar, 0); }

void AvatarRoamWeb::Think()
{
    mode->On_80130734();
    AvatarModeRoam__UpdateScriptLimits(mode);
    AvatarRoamWeb__UpdateJumpScale(this);
}

void AvatarRoamWeb::BeginStep(F32)
{
    FindWeb(this);
    AvatarRoamWeb__UpdateJumpScale(this);
    AvatarModeRoam__BeginStep((char*)mode);
}

// In the air: if the web has a target the avatar is sent there.
void AvatarRoamWeb::EndStep(F32 dt)
{
    if (!mode->onGround && web) {
        Vec3f target;
        F32 unused;     // only takes room on the stack
        F32 minHeight, maxSpeed, maxMiss;
        if (CTrampoline__GetTarget((CTrampoline*)(CActor*)web, &target, &minHeight, &maxSpeed, &maxMiss))
            AvatarModeRoam__StartGoTo((char*)mode, &target, minHeight, maxSpeed, maxMiss);
    }
    AvatarModeRoam__EndStep(mode, dt);
}

// Moves the bottom of the box to the position of the avatar, as far as the smallest box of the body allows.
void AvatarRoamWeb::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    CAvatar__SetBoundsMinY(avatar, 0.0f);
    avatar->Actor_v17();
}

extern "C" {
// Sets how high the web throws the avatar: with the button TrampJumpScale, else a part of TrampRoamScale that grows with the
// walking speed up to TrampRoamSpeedLimit.
void AvatarRoamWeb__UpdateJumpScale(AvatarRoamWeb* self)
{
    CTrampoline* web = (CTrampoline*)(CActor*)self->web;
    if (!web) return;
    if ((S32)self->flags < 0) {
        web->jumpScale = self->mode->tuning.form->TrampJumpScale;
        return;
    }
    float speed = GetScriptVarFloat(self->avatar, "longitudinalSpeed", 0);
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

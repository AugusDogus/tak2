// AvatarRoamBoar, the boar form.
#define OWNS_8015810C
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/world.h"

// Inputs of AvatarInputMap, by the keys of the default mapping, and the column of its handlers.
enum { INPUT_B = 0, INPUT_A = 4 };
enum { PRESSED = 0 };

// Script ids of the avatar.
enum {
    SCRIPT_STAND = 0x100,
    SCRIPT_JUMP = 0x300
};

extern "C" {
void SetInputMap(CAvatar* avatar, AvatarInputMap* inputs) asm("CAvatar__SetInputMap");
void SetScriptVar(CAvatar* avatar, const char* name, int value, int thread) asm("CActor__SetAnimScriptVarInt");
int FindBone(CAvatar* avatar, const char* name, U8* bone) asm("CActor__GetBoneMatrix");
void ShowHint(HintTable* hints, int hint, float seconds, int locked) asm("CGameMgr__ShowHint");
void SetRoamForm(AvatarRoamTuning* tuning, AvatarRoamForm* form) asm("AvatarRoamTuning__SetForm");
void SetAirTuning(AvatarRoamTuning* tuning, AvatarAirTuning* air) asm("AvatarRoamTuning__SetAir");
void BeginRoamStep(AvatarModeRoam* mode) asm("AvatarModeRoam__BeginStep");
void AfterRoamSteps(AvatarModeRoam* mode) asm("AvatarModeRoam__AfterSteps");
void SetItemPath(AvatarItemUse* item, const char* path) asm("AvatarItemUse__Begin");
void UpdateItem(AvatarItemUse* item, float rate) asm("AvatarItemUse__AfterSteps");
void EndItem(AvatarItemUse* item) asm("AvatarItemUse__End");

void fn_8015ADD0(AvatarRoamBoar* self);
}

extern template struct FunctorA<AvatarRoamBoar>;
extern template struct FunctorB<AvatarRoamBoar>;

static inline bool OnSteepGround(const AvatarModeRoam* mode)
{
    bool steep = false;
    if (mode->onGround && mode->steep) steep = true;
    return steep;
}

AvatarRoamBoar::AvatarRoamBoar(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      item(avatar, &inputs),
      on_120(this, &AvatarRoamBoar::On_8015ADB0),
      on_130(this, &AvatarRoamBoar::On_8015AA30),
      on_140(this, &AvatarRoamBoar::On_8015AAA4),
      on_150(this, &AvatarRoamBoar::On_8015AB24),
      on_160(this, &AvatarRoamBoar::On_8015AAEC),
      on_170(this, &AvatarRoamBoar::On_8015AB6C)
{
}

// The handlers on_150, on_160 and on_170 are not put into the map.
void AvatarRoamBoar::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &on_120;
    map.handlers[INPUT_A][PRESSED] = &on_130;
    map.handlers[INPUT_B][PRESSED] = &on_140;
}

void AvatarRoamBoar::TuningChanged() {}

extern "C" {
// Input A: jumps, but not from a steep slope.
void AvatarRoamBoar__Jump(AvatarRoamBoar* self)
{
    if (!OnSteepGround(self->mode) && self->mode->onGround) CAvatar__StartAnimation(self->avatar, SCRIPT_JUMP, 0, 0, 0, 1);
}

// Input B: starts script 0x6B00.
void fn_8015AAA4(AvatarRoamBoar* self)
{
    if (self->mode->onGround) CAvatar__StartAnimation(self->avatar, 0x6B00, 0, 0, 0, 1);
}

int fn_8015AAEC(AvatarRoamBoar* self) { return CAvatar__StartAnimation(self->avatar, SCRIPT_STAND, 0, 0, 0, 1); }

void fn_8015AB24(AvatarRoamBoar* self)
{
    if (self->mode->onGround) CAvatar__StartAnimation(self->avatar, 0x6C00, 0, 0, 0, 1);
}

int fn_8015AB6C(AvatarRoamBoar* self) { return CAvatar__StartAnimation(self->avatar, SCRIPT_STAND, 0, 0, 0, 1); }
}

// The bones of the feet are looked up again, because the model is another one. End puts the old ones back.
void AvatarRoamBoar::Begin()
{
    SetItemPath(&item, "AnmlBoundBo");
    CAvatar* a = avatar;
    footBones[1] = a->rightFootBone;
    footBones[0] = a->leftFootBone;
    FindBone(a, "footLeft", &a->leftFootBone);
    FindBone(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* m = mode;
    CAvatar* b = avatar;
    footBones[2] = m->toesLeftBone;
    footBones[3] = m->toesRightBone;
    U8 left = b->leftFootBone;
    U8 right = b->rightFootBone;
    m->toesLeftBone = left;
    m->toesRightBone = right;
    SetRoamForm(&mode->tuning, &mode->tuning.Boar);
    SetAirTuning(&mode->tuning, &mode->tuning.StandardAir);
    SetInputMap(avatar, &inputs);
    SetScriptVar(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, SCRIPT_STAND, 1, 1, 0, 1);
    LazyValueBase* control = avatar->control;
    S32 on = 1;
    control->Set(&on);
    ShowHint(&gGame->hints, 0, 0.0f, 0);
}

void AvatarRoamBoar::BeginStep(F32 dt) { BeginRoamStep(mode); }

void AvatarRoamBoar::AfterSteps()
{
    AfterRoamSteps(mode);
    UpdateItem(&item, 1.0f);
    fn_8015ADD0(this);
}

void AvatarRoamBoar::End()
{
    EndItem(&item);
    avatar->rightFootBone = footBones[1];
    avatar->leftFootBone = footBones[0];
    U8 left = footBones[2];
    U8 right = footBones[3];
    AvatarModeRoam* m = mode;
    m->toesLeftBone = left;
    m->toesRightBone = right;
}

extern "C" {
// The stick (x, y).
void AvatarRoamBoar__Stick(AvatarRoamBoar* self, float x, float y) { AvatarRoamState__OnStick((char*)self, x, y); }

void fn_8015ADD0(AvatarRoamBoar* self) {}
}

int AvatarRoamBoar::GetSaveSize() { return 16; }

// Only two values are written, although the size is that of four.
int AvatarRoamBoar::Save(void* data, int save)
{
    Vec2f* values = (Vec2f*)data;
    if (save) {
        values->x = unk_180;
        values->y = unk_184;
    } else {
        Begin();
        unk_180 = values->x;
        unk_184 = values->y;
    }
    return AvatarRoamBoar::GetSaveSize();
}

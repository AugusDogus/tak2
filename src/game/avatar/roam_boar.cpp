// AvatarRoamBoar, the boar form.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/world.h"

// Animations of the avatar.
enum {
    ANIM_BOAR_ATTACK = 0x6B00,
    ANIM_BOAR_ATTACK_2 = 0x6C00
};

AvatarRoamBoar::AvatarRoamBoar(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      animalForm(avatar, &inputs),
      onStick(this, &AvatarRoamBoar::OnStick),
      onJump(this, &AvatarRoamBoar::Jump),
      onAttack(this, &AvatarRoamBoar::Attack),
      onAttack2(this, &AvatarRoamBoar::Attack2),
      onEndAttack(this, &AvatarRoamBoar::EndAttack),
      onEndAttack2(this, &AvatarRoamBoar::EndAttack2)
{
}

// The handlers onAttack2, onEndAttack and onEndAttack2 are not put into the map.
void AvatarRoamBoar::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &onStick;
    map.handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJump;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &onAttack;
}

void AvatarRoamBoar::TuningChanged() {}

// A: jumps, but not from a steep slope.
void AvatarRoamBoar::Jump()
{
    if (!mode->OnSteepGround() && mode->onGround) CAvatar__StartAnimation(avatar, AVATAR_ANIM_JUMP, 0, 0, 0, 1);
}

// B: attacks.
void AvatarRoamBoar::Attack()
{
    if (mode->onGround) CAvatar__StartAnimation(avatar, ANIM_BOAR_ATTACK, 0, 0, 0, 1);
}

// The next three are handlers without a button: the end of the attack, and another attack with its end.
void AvatarRoamBoar::EndAttack() { CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 0, 0, 0, 1); }

void AvatarRoamBoar::Attack2()
{
    if (mode->onGround) CAvatar__StartAnimation(avatar, ANIM_BOAR_ATTACK_2, 0, 0, 0, 1);
}

void AvatarRoamBoar::EndAttack2() { CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 0, 0, 0, 1); }

// The bones of the feet are looked up again, because the model is another one. End puts the old ones back.
void AvatarRoamBoar::Begin()
{
    AvatarAnimalForm__Begin(&animalForm, "AnmlBoundBo");
    CAvatar* owner = avatar;
    savedFootBones[1] = owner->rightFootBone;
    savedFootBones[0] = owner->leftFootBone;
    CActor__FindBoneId(owner, "footLeft", &owner->leftFootBone);
    CActor__FindBoneId(avatar, "footRight", &avatar->rightFootBone);
    AvatarModeRoam* roam = mode;
    CAvatar* feet = avatar;
    savedFootBones[2] = roam->toesLeftBone;
    savedFootBones[3] = roam->toesRightBone;
    U8 left = feet->leftFootBone;
    U8 right = feet->rightFootBone;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
    AvatarRoamTuning__SetForm(&mode->tuning, &mode->tuning.Boar);
    AvatarRoamTuning__SetAir(&mode->tuning, &mode->tuning.StandardAir);
    CAvatar__SetInputMap(avatar, &inputs);
    CActor__SetAnimScriptVarInt(avatar, "underControl", 1, 0);
    CAvatar__StartAnimation(avatar, AVATAR_ANIM_STAND, 1, 1, 0, 1);
    LazyValueBase* control = avatar->control;
    S32 on = 1;
    control->Set(&on);
    HintTable__Show(&gGame->hints, 0, 0.0f, 0);
}

void AvatarRoamBoar::BeginStep() { AvatarModeRoam__BeginStep(mode); }

void AvatarRoamBoar::AfterSteps()
{
    AvatarModeRoam__AfterSteps(mode);
    AvatarAnimalForm__AfterSteps(&animalForm, 1.0f);
    AvatarRoamBoar__EmptyAfterSteps(this);
}

void AvatarRoamBoar::End()
{
    AvatarAnimalForm__End(&animalForm);
    avatar->rightFootBone = savedFootBones[1];
    avatar->leftFootBone = savedFootBones[0];
    U8 left = savedFootBones[2];
    U8 right = savedFootBones[3];
    AvatarModeRoam* roam = mode;
    roam->toesLeftBone = left;
    roam->toesRightBone = right;
}

// The stick (x, y).
void AvatarRoamBoar::OnStick(float x, float y) { AvatarRoamState__OnStick(this, x, y); }

void AvatarRoamBoar__EmptyAfterSteps(AvatarRoamBoar* self) {}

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

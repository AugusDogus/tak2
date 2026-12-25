// The guardian form of the avatar: setup of the state and its buttons.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/inline/avatar_helpers.h"

// Animations of the avatar, see roam_guardian_state.cpp.
enum {
    ANIM_THROW = 0x6A00
};

AvatarRoamGuardian::AvatarRoamGuardian(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onStick(this, &AvatarRoamGuardian::OnStick),
      onThrow(this, &AvatarRoamGuardian::Throw),
      onCatch(this, &AvatarRoamGuardian::StartCatch),
      onEndCatch(this, &AvatarRoamGuardian::EndCatch)
{
}

void AvatarRoamGuardian::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &onStick;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_PRESSED] = &onCatch;
    map.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &onCatch;
    map.handlers[AVATAR_INPUT_B][AVATAR_INPUT_RELEASED] = &onEndCatch;
    map.handlers[AVATAR_INPUT_X][AVATAR_INPUT_RELEASED] = &onEndCatch;
    map.handlers[AVATAR_INPUT_Y][AVATAR_INPUT_PRESSED] = &onThrow;
}

void AvatarRoamGuardian::TuningChanged() {}

// Y: throws the fireball that is held. It leaves the hand in EndStep, when the animation has got that far.
void AvatarRoamGuardian::Throw()
{
    if (holding) {
        CAvatar__StartAnimation(avatar, ANIM_THROW, 1, 1, 0, 1);
        throwing = 1;
    }
}

// B or X: gets ready to catch a fireball, for at most 1.5 seconds.
void AvatarRoamGuardian::StartCatch()
{
    catching = 1;
    catchTime = 1.5f;
    CAvatar__StartAnimation(avatar, ANIM_CATCH, 1, 1, 0, 1);
}

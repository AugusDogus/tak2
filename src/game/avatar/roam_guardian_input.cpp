// The guardian form of the avatar: setup of the state and its buttons.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"
#include "game/inline/avatar_helpers.h"

// Animations of the avatar, see roam_guardian_state.cpp.
enum {
    ANIM_THROW = 0x6A00
};

#ifndef WHOLE_UNIT
extern template struct FunctorA<AvatarRoamGuardian>;
extern template struct FunctorB<AvatarRoamGuardian>;
#endif

AvatarRoamGuardian::AvatarRoamGuardian(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onStick(this, &AvatarRoamGuardian::OnStick),
      onThrow(this, &AvatarRoamGuardian::OnThrow),
      onCatch(this, &AvatarRoamGuardian::OnCatch),
      onEndCatch(this, &AvatarRoamGuardian::OnEndCatch)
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

extern "C" {
// Y: throws the fireball that is held. It leaves the hand in EndStep, when the animation has got that far.
void AvatarRoamGuardian__Throw(AvatarRoamGuardian* self)
{
    if (self->holding) {
        CAvatar__StartAnimation(self->avatar, ANIM_THROW, 1, 1, 0, 1);
        self->throwing = 1;
    }
}

// B or X: gets ready to catch a fireball, for at most 1.5 seconds.
int AvatarRoamGuardian__StartCatch(AvatarRoamGuardian* self)
{
    self->catching = 1;
    self->catchTime = 1.5f;
    return CAvatar__StartAnimation(self->avatar, ANIM_CATCH, 1, 1, 0, 1);
}
}

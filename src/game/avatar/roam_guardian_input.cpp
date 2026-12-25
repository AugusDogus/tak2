// The guardian form of the avatar: setup of the state and its buttons.
#define OWNS_801795D8
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"

extern template struct FunctorA<AvatarRoamGuardian>;
extern template struct FunctorB<AvatarRoamGuardian>;

AvatarRoamGuardian::AvatarRoamGuardian(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamGuardian::On_8017CE34),
      on_120(this, &AvatarRoamGuardian::On_8017C678),
      on_130(this, &AvatarRoamGuardian::On_8017C6D0),
      on_140(this, &AvatarRoamGuardian::On_8017C720)
{
}

void AvatarRoamGuardian::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &on_110;
    map.handlers[0][0] = &on_130;
    map.handlers[5][0] = &on_130;
    map.handlers[0][1] = &on_140;
    map.handlers[5][1] = &on_140;
    map.handlers[2][0] = &on_120;
}

void AvatarRoamGuardian::TuningChanged() {}

extern "C" {
// Input 2 pressed.
void fn_8017C678(AvatarRoamGuardian* self)
{
    if (self->armed) {
        CAvatar__StartAnimation(self->avatar, 0x6A00, 1, 1, 0, 1);
        self->loaded = 1;
    }
}

// Input 0 or 5 pressed.
int fn_8017C6D0(AvatarRoamGuardian* self)
{
    self->coolingDown = 1;
    self->cooldown = 1.5f;
    return CAvatar__StartAnimation(self->avatar, 0x5B00, 1, 1, 0, 1);
}
}

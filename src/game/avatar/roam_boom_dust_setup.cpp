// AvatarRoamBoomDust, carrying and throwing an exploding barrel: constructor, destructor and Init.
#include "game/functions.h"
#include "game/avatar_modes.h"

#ifndef WHOLE_UNIT
extern template struct FunctorA<AvatarRoamBoomDust>;
#endif

AvatarRoamBoomDust::AvatarRoamBoomDust(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode), onThrow(this, &AvatarRoamBoomDust::OnThrow)
{
}

AvatarRoamBoomDust::~AvatarRoamBoomDust() {}

// X throws, alone or with the shift key.
void AvatarRoamBoomDust::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &on_F4;
    map.handlers[AVATAR_INPUT_X][AVATAR_INPUT_PRESSED] = &onThrow;
    map.handlers[AVATAR_INPUT_L_X][AVATAR_INPUT_PRESSED] = &onThrow;
    carried = 0;
    memset(puffs, 0, sizeof(puffs));
    puffsActive = 0;
    fuseSound = 0;
}

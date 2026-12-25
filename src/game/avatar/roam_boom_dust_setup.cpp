// AvatarRoamBoomDust, carrying and throwing an object: constructor, destructor and Init.
#define OWNS_8015810C
#include "game/functions.h"
#include "game/avatar_modes.h"

extern template struct FunctorA<AvatarRoamBoomDust>;

AvatarRoamBoomDust::AvatarRoamBoomDust(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode), on_110(this, &AvatarRoamBoomDust::On_8015C718)
{
}

AvatarRoamBoomDust::~AvatarRoamBoomDust() {}

// Input X, alone or with the shift key, throws.
void AvatarRoamBoomDust::Init()
{
    AvatarInputMap& map = inputs;
    map.stick = &on_F4;
    map.handlers[5][0] = &on_110;
    map.handlers[6][0] = &on_110;
    carried = 0;
    memset(puffs, 0, sizeof(puffs));
    puffsActive = 0;
    splashSound = 0;
}

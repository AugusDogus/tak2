// AvatarRoamStandard, walking, jumping and fighting on foot: constructor, destructor and Init.
#include "game/functions.h"
#include "game/avatar_modes.h"

// A row and a column of AvatarInputMap::handlers.
enum { INPUT_A = 4 };
enum { INPUT_PRESSED = 0 };

extern template struct FunctorA<AvatarRoamStandard>;

AvatarRoamStandard::AvatarRoamStandard(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      on_110(this, &AvatarRoamStandard::On_8012B7A8),
      on_120(this, &AvatarRoamStandard::On_8012B850),
      on_130(this, &AvatarRoamStandard::On_8012D504),
      on_140(this, &AvatarRoamStandard::On_8012C6E0),
      on_150(this, &AvatarRoamStandard::On_8012CE74),
      on_160(this, &AvatarRoamStandard::On_8012D098),
      on_170(this, &AvatarRoamStandard::On_8012D26C),
      on_180(this, &AvatarRoamStandard::On_8012D508),
      on_190(this, &AvatarRoamStandard::On_8012DA74),
      on_1A0(this, &AvatarRoamStandard::On_8012DCDC),
      on_1B0(this, &AvatarRoamStandard::On_8012DF40),
      on_1C0(this, &AvatarRoamStandard::On_8012C250),
      on_1D0(this, &AvatarRoamStandard::On_8012C274),
      on_1E0(this, &AvatarRoamStandard::On_8012C0E4),
      on_1F0(this, &AvatarRoamStandard::On_8012C018),
      on_200(this, &AvatarRoamStandard::On_8012C58C),
      on_210(this, &AvatarRoamStandard::On_8012E19C),
      on_220(this, &AvatarRoamStandard::On_8012B7A4),
      on_230(this, &AvatarRoamStandard::On_8012B6F4),
      on_240(this, &AvatarRoamStandard::On_8012B7A0),
      on_250(this, &AvatarRoamStandard::On_8012B63C),
      on_260(this, &AvatarRoamStandard::On_8012BF78),
      on_270(this, &AvatarRoamStandard::On_8012BFC8),
      on_280(this, &AvatarRoamStandard::On_8012E33C),
      on_290(this, &AvatarRoamStandard::On_8012E3D8),
      on_2A0(this, &AvatarRoamStandard::On_8012E5A8),
      on_2B0(this, &AvatarRoamStandard::On_8012ED8C),
      on_2C0(this, &AvatarRoamStandard::On_8012EE60),
      on_2D0(this, &AvatarRoamStandard::On_8012EF10)
{
    unk_2E0 = 0;
    unk_328 = 0.0f;
}

AvatarRoamStandard::~AvatarRoamStandard() {}

// Installs the handlers of the stick and of the A button; AvatarRoamStandard__BindInputs chooses the others by what the avatar
// can do.
void AvatarRoamStandard::Init()
{
    AvatarInputMap* map = &inputs;
    map->handlers[INPUT_A][INPUT_PRESSED] = &on_110;
    map->stick = &on_F4;
}

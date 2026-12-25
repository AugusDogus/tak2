// AvatarRoamStandard, walking, jumping and fighting on foot: constructor, destructor and Init.
#include "game/functions.h"
#include "game/avatar_modes.h"

// A row and a column of AvatarInputMap::handlers.
enum { INPUT_A = 4 };
enum { INPUT_PRESSED = 0 };

extern template struct FunctorA<AvatarRoamStandard>;

AvatarRoamStandard::AvatarRoamStandard(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onJump(this, &AvatarRoamStandard::OnJump),
      onJumpAtMount(this, &AvatarRoamStandard::OnJumpAtMount),
      onReleaseAirAttack(this, &AvatarRoamStandard::OnReleaseAirAttack),
      onSwing(this, &AvatarRoamStandard::OnSwing),
      onPressThrow(this, &AvatarRoamStandard::OnPressThrow),
      onPressAction(this, &AvatarRoamStandard::OnPressAction),
      onAirAttack(this, &AvatarRoamStandard::OnAirAttack),
      onHoldSwing(this, &AvatarRoamStandard::OnHoldSwing),
      onReleaseThrow(this, &AvatarRoamStandard::OnReleaseThrow),
      onHoldThrow(this, &AvatarRoamStandard::OnHoldThrow),
      onReleaseJujuThrow(this, &AvatarRoamStandard::OnReleaseJujuThrow),
      onBolaRelease(this, &AvatarRoamStandard::OnBolaRelease),
      onBolaReleaseAlt(this, &AvatarRoamStandard::OnBolaReleaseAlt),
      onStartBolaMode2(this, &AvatarRoamStandard::OnStartBolaMode2),
      onStartBolaThrow(this, &AvatarRoamStandard::OnStartBolaThrow),
      onReleaseBolaMode2(this, &AvatarRoamStandard::OnReleaseBolaMode2),
      onUseBlowgun(this, &AvatarRoamStandard::OnUseBlowgun),
      on_220(this, &AvatarRoamStandard::On_8012B7A4),
      on_230(this, &AvatarRoamStandard::On_8012B6F4),
      on_240(this, &AvatarRoamStandard::On_8012B7A0),
      on_250(this, &AvatarRoamStandard::On_8012B63C),
      onSelectNextItem(this, &AvatarRoamStandard::OnSelectNextItem),
      onSelectPreviousItem(this, &AvatarRoamStandard::OnSelectPreviousItem),
      onThrowMagicSphere(this, &AvatarRoamStandard::OnThrowMagicSphere),
      onToggleBolas(this, &AvatarRoamStandard::OnToggleBolas),
      onSendGo(this, &AvatarRoamStandard::OnSendGo),
      onPressSpiritAttack(this, &AvatarRoamStandard::OnPressSpiritAttack),
      onHoldSpiritAttack(this, &AvatarRoamStandard::OnHoldSpiritAttack),
      onReleaseSpiritAttack(this, &AvatarRoamStandard::OnReleaseSpiritAttack)
{
    itemEmitter = 0;
    nextThrowTime = 0.0f;
}

AvatarRoamStandard::~AvatarRoamStandard() {}

// Installs the handlers of the stick and of the A button; AvatarRoamStandard__BindInputs chooses the others by what the avatar
// can do.
void AvatarRoamStandard::Init()
{
    AvatarInputMap* map = &inputs;
    map->handlers[INPUT_A][INPUT_PRESSED] = &onJump;
    map->stick = &on_F4;
}

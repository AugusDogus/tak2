// AvatarRoamStandard, walking, jumping and fighting on foot: constructor, destructor and Init.
#include "game/functions.h"
#include "game/avatar_modes.h"
#include "game/inline/avatar_helpers.h"

AvatarRoamStandard::AvatarRoamStandard(CAvatar* avatar, AvatarModeRoam* mode)
    : AvatarRoamState(avatar, mode),
      onJump(this, &AvatarRoamStandard::OnJump),
      onJumpAtMount(this, &AvatarRoamStandard::JumpAtMount),
      onReleaseAirAttack(this, &AvatarRoamStandard::ReleaseAirAttack),
      onSwing(this, &AvatarRoamStandard::Swing),
      onPressThrow(this, &AvatarRoamStandard::PressThrow),
      onPressAction(this, &AvatarRoamStandard::PressAction),
      onAirAttack(this, &AvatarRoamStandard::AirAttack),
      onHoldSwing(this, &AvatarRoamStandard::HoldSwing),
      onReleaseThrow(this, &AvatarRoamStandard::ReleaseThrow),
      onHoldThrow(this, &AvatarRoamStandard::HoldThrow),
      onReleaseJujuThrow(this, &AvatarRoamStandard::ReleaseJujuThrow),
      onBolaRelease(this, &AvatarRoamStandard::OnBolaRelease),
      onBolaReleaseAlt(this, &AvatarRoamStandard::OnBolaReleaseAlt),
      onStartBolaMode2(this, &AvatarRoamStandard::StartBolaMode2),
      onStartBolaThrow(this, &AvatarRoamStandard::StartBolaThrow),
      onReleaseBolaMode2(this, &AvatarRoamStandard::ReleaseBolaMode2),
      onUseBlowgun(this, &AvatarRoamStandard::UseBlowgun),
      onUnusedHandlerA(this, &AvatarRoamStandard::UnusedHandlerA),
      onCheckMana(this, &AvatarRoamStandard::CheckMana),
      onUnusedHandlerB(this, &AvatarRoamStandard::UnusedHandlerB),
      onCheckItemMana(this, &AvatarRoamStandard::CheckItemMana),
      onSelectNextItem(this, &AvatarRoamStandard::SelectNextItem),
      onSelectPreviousItem(this, &AvatarRoamStandard::SelectPreviousItem),
      onThrowMagicSphere(this, &AvatarRoamStandard::ThrowMagicSphere),
      onToggleBolas(this, &AvatarRoamStandard::ToggleBolas),
      onSendGo(this, &AvatarRoamStandard::SendGo),
      onPressSpiritAttack(this, &AvatarRoamStandard::PressSpiritAttack),
      onHoldSpiritAttack(this, &AvatarRoamStandard::HoldSpiritAttack),
      onReleaseSpiritAttack(this, &AvatarRoamStandard::ReleaseSpiritAttack)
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
    map->handlers[AVATAR_INPUT_A][AVATAR_INPUT_PRESSED] = &onJump;
    map->stick = &onStick;
}

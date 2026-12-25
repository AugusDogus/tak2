// AvatarRoamSheep, carrying a sheep: constructor and destructor.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"

#ifndef WHOLE_UNIT
extern template struct FunctorA<AvatarRoamSheep>;
#endif

AvatarRoamSheep::AvatarRoamSheep(CAvatar* owner, AvatarModeRoam* mode)
    : AvatarRoamState(owner, mode),
      on_110(this, &AvatarRoamSheep::On_8014233C),
      on_120(this, &AvatarRoamSheep::On_801423F0)
{
    flags = 0;
    AvatarRegisterScriptFunction(avatar, ScriptThunk_MoveSheepToTarget, "MoveSheepToTarget", this, 0);
    AvatarRegisterScriptFunction(avatar, ScriptThunk_MoveSheepFromTarget, "MoveSheepFromTarget", this, 0);
    AvatarRegisterScriptFunction(avatar, ScriptThunk_SheepIsOn, "SheepIsOn", this, 0);
    AvatarRegisterScriptFunction(avatar, ScriptThunk_SheepIsOff, "SheepIsOff", this, 0);
    AvatarRegisterScriptFunction(avatar, ScriptThunk_SheepWearShrinkDave, "SheepWearShrinkDave", this, 0);
    sound = 0;
}

AvatarRoamSheep::~AvatarRoamSheep()
{
    if (sound) SfxLoop__Stop((S32*)&sound);
}

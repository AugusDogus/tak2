// AvatarRoamSheep, carrying a sheep: constructor and destructor.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/avatar_modes.h"

AvatarRoamSheep::AvatarRoamSheep(CAvatar* owner, AvatarModeRoam* mode)
    : AvatarRoamState(owner, mode),
      onPutDown(this, &AvatarRoamSheep::OnPutDown),
      onBleat(this, &AvatarRoamSheep::OnBleat)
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
    if (sound) Sound__StopHandle((S32*)&sound);
}

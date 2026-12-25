// Entries of the script functions of the avatar: a script calls them with the avatar they were registered for.
#include "game/functions.h"
#include "game/avatar.h"
#include "game/script.h"

#ifndef WHOLE_UNIT       // there they are inline in the headers
// All functions of the avatar take the avatar and the script thread, though some have no use for the thread.
typedef void (*AvatarScriptFn)(CAvatar* avatar, int thread);

#define SCRIPT_THUNK(name) \
    void ScriptThunk_##name(ts_Actor* ts, int thread, CAvatar* avatar) { ((AvatarScriptFn)name)(avatar, thread); }

extern "C" {
SCRIPT_THUNK(SetAnimationRate)
SCRIPT_THUNK(DebugSignal)
SCRIPT_THUNK(ShowBoneWeapon)
SCRIPT_THUNK(ShowSnowboard)
SCRIPT_THUNK(PlayIdleVoiceOver)
SCRIPT_THUNK(PlaySplatVoiceOver)
SCRIPT_THUNK(OffsetActor)
SCRIPT_THUNK(SetCamTarget)
SCRIPT_THUNK(AvatarTriggerEvent)
SCRIPT_THUNK(ClearTripTriggerFlag)
SCRIPT_THUNK(TempAvatarPlaySfx)
SCRIPT_THUNK(AvatarSay)
SCRIPT_THUNK(AvatarStopLoopSfx)
SCRIPT_THUNK(AvatarShowParticleEffect)
SCRIPT_THUNK(AvatarAdjustHealth)
SCRIPT_THUNK(AvatarOnSurface)
SCRIPT_THUNK(AvatarCheckCamNoY)
}
#endif

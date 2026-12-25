// The voice line of an actor: CActorSoundEmitter plays one at a time, at the head bone.
#include "game/functions.h"
#include "game/actor.h"
#include "game/sound.h"


// Does nothing but print a message while the last line still plays.
void CActorSoundEmitter::PlayVoice(const char* name)
{
    if (voice && !SfxPlayer__HasVoice(player, voice)) {
        SfxPlayer__StopVoice(player, &voice);
    } else if (voice) {
        DebugPrintf("CActorSoundEmitter::PlayVoice() : effect dropped (voice already playing): %s.\n", name);
        return;
    }
    VoiceHandle* started = player->CreateVoiceForSound(name);
    if (!started) DebugPrintf("CActorSoundEmitter::PlayVoice() : missing effect: %s.\n", name);

    Vec3f pos;
    pos.Zero();
    U8 bone;
    if (CActor__GetBoneMatrix(owner, "head", &bone)) pos = CActor__GetBoneStartModelPos(owner, bone);
    else DebugPrintf("CActorSoundEmitter::PlayVoice() : missing head bone.\n");
    Sfx3DPlayer__SetVoicePosition((Sfx3DPlayer*)player, started, &pos);
    if (!SfxPlayer__StartVoice(player, started))
        DebugPrintf("CActorSoundEmitter::PlayVoice() : voice effect dropped (play failed): %s.\n", name);
    voice = started;
}

void CActorSoundEmitter::StopVoice()
{
    SfxPlayer__StopVoice(player, &voice);
    voice = 0;
}

int CActorSoundEmitter::IsVoicePlaying() { return SfxPlayer__HasVoice(player, voice); }

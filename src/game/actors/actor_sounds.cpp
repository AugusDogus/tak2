// CActorSoundEmitter: the sounds that an actor makes, played by its own player that follows the actor.
#include "game/functions.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/sound.h"

// Aliases: the shared declarations have other types.
extern "C" {
void DestroyPlayer(CSoundMgr* sound, SfxPlayer* player, int finishVoices) asm("Audio__DestroySfxPlayer");
int StopPlayerVoice(SfxPlayer* player, GP(VoiceHandle)* voice) asm("SfxPlayer__StopVoice");
}

// group is the address of the name of the sound group of the actor.
CActorSoundEmitter::CActorSoundEmitter(CActor* actor, int group)
{
    voice = 0;
    owner = actor;
    player = (ActorSfxPlayer*)Audio__CreateActorSfxPlayer(gSound, actor->ts->actorInfo.name, (const char*)group);
    Sfx3DPlayer__SetFrame(player, &owner->rot, &owner->pos);
    Sfx3DPlayer__SetFrameVelocity(player, &owner->vel);
}

CActorSoundEmitter::~CActorSoundEmitter()
{
    if (voice) StopPlayerVoice(player, &voice);
    DestroyPlayer(gSound, player, 1);
}

void CActorSoundEmitter::PlaySoundNoOffset(const char* sound)
{
    Vec3f offset(0.0f, 0.0f, 0.0f);
    PlaySound(sound, &offset);
}

void CActorSoundEmitter::PlaySound(const char* sound, Vec3f* offset)
{
    VoiceHandle* handle = player->CreateVoiceForSound(sound);
    Sfx3DPlayer__SetVoicePosition((Sfx3DPlayer*)player, handle, offset);
    SfxPlayer__StartVoice(player, handle);
    ActorSfxPlayer__ReleaseUnlessLooped((ActorSfxPlayer*)player, handle);
}

// Plays a sound at the start of a bone, or at the origin of the actor if the bone does not exist.
void CActorSoundEmitter::PlayAtBone(const char* sound, const char* bone)
{
    Vec3f offset;
    ZeroVec(offset);
    U8 id;
    if (CActor__GetBoneMatrix(owner, bone, &id)) offset = CActor__GetBoneStartModelPos(owner, id);
    else DebugPrintf("CActorSoundEmitter::PlayAtBone() : missing bone: %s.\n", bone);
    PlaySound(sound, &offset);
}

int CActorSoundEmitter::Stop(const char* sound) { return ActorSfxPlayer__StopSound(player, sound); }

int CActorSoundEmitter::ChangeVolume(const char* sound, F32 volume) { return ActorSfxPlayer__SetSoundVolume(player, sound, volume); }

int CActorSoundEmitter::ChangePitch(const char* sound, F32 pitch) { return ActorSfxPlayer__SetSoundPitch(player, sound, pitch); }

bool CActorSoundEmitter::IsPlaying(const char* sound) { return ActorSfxPlayer__IsSoundPlaying(player, sound); }

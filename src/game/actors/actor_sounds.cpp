// CActorSoundEmitter: the sounds that an actor makes, played by its own player that follows the actor.
#define OWNS_8023B8C8
#include "game/functions.h"
#include "game/actor.h"
#include "game/script.h"
#include "game/sound.h"

extern "C" {
int CActor__GetBoneMatrix(CActor* actor, const char* name, U8* bone);
Vec3f CActor__GetBoneStartModelPos(CActor* actor, int bone);

SfxPlayer* CreatePlayer(CSoundMgr* sound, const char* name, int group) asm("Audio__CreateActorSfxPlayer");
void DestroyPlayer(CSoundMgr* sound, SfxPlayer* player, int) asm("Audio__DestroySfxPlayer");
void FollowFrame(SfxPlayer* player, const Mtx33* rot, const Vec3f* pos) asm("Sfx3DPlayer__SetFrame");
void FollowVelocity(SfxPlayer* player, const Vec3f* vel) asm("Sfx3DPlayer__SetFrameVelocity");
int StopPlayerVoice(SfxPlayer* player, GP(VoiceHandle)* voice) asm("SfxPlayer__StopVoice");
int StopPlayerSound(SfxPlayer* player, const char* sound) asm("ActorSfxPlayer__StopSound");
int SetPlayerVolume(SfxPlayer* player, const char* sound, float volume) asm("ActorSfxPlayer__SetSoundVolume");
int SetPlayerPitch(SfxPlayer* player, const char* sound, float pitch) asm("ActorSfxPlayer__SetSoundPitch");
bool IsPlayerPlaying(SfxPlayer* player, const char* sound) asm("ActorSfxPlayer__IsSoundPlaying");
}

// arg is the name of the sound group of the actor.
CActorSoundEmitter::CActorSoundEmitter(CActor* actor, int arg)
{
    voice = 0;
    owner = actor;
    player = CreatePlayer(gSound, actor->ts->actorInfo.name, arg);
    FollowFrame(player, &owner->rot, &owner->pos);
    FollowVelocity(player, &owner->vel);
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

int CActorSoundEmitter::Stop(const char* sound) { return StopPlayerSound(player, sound); }

int CActorSoundEmitter::ChangeVolume(const char* sound, F32 volume) { return SetPlayerVolume(player, sound, volume); }

int CActorSoundEmitter::ChangePitch(const char* sound, F32 pitch) { return SetPlayerPitch(player, sound, pitch); }

bool CActorSoundEmitter::IsPlaying(const char* sound) { return IsPlayerPlaying(player, sound); }

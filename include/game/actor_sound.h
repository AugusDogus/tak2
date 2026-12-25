#ifndef GAME_ACTOR_SOUND_H
#define GAME_ACTOR_SOUND_H
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

class ActorSfxPlayer;
class CActor;
struct VoiceHandle;

// Sounds of one actor. The class name is original, from the messages it prints.
class CActorSoundEmitter {
public:
    GP(CActor) owner;
    GP(ActorSfxPlayer) player;   // 0x04
    GP(VoiceHandle) voice;  // 0x08, the voice line that plays, or 0
    // vtable pointer at 0x0C

    // group is the address of the name of a sound group.
    CActorSoundEmitter(CActor* owner, int group);                                   // 0x8023D93C
    virtual ~CActorSoundEmitter();                                                  // slot 0, 0x8023D9B8
    virtual void PlaySoundNoOffset(const char* sound);                              // slot 1, 0x8023DA28
    virtual void PlayAtBone(const char* sound, const char* bone);                   // slot 2, 0x8023DAEC
    virtual void PlaySound(const char* sound, Vec3f* offset);                       // slot 3, 0x8023DA78
    virtual int Stop(const char* sound);                                            // slot 4, 0x8023DBB0, Sfx__Stop
    virtual int ChangeVolume(const char* sound, F32 volume);                        // slot 5, 0x8023DBD4, Sfx__ChangeVolume
    virtual int ChangePitch(const char* sound, F32 pitch);                          // slot 6, 0x8023DBF8, Sfx__ChangePitch
    virtual bool IsPlaying(const char* sound);                                      // slot 7, 0x8023DC1C, Sfx__IsPlaying
    virtual void PlayVoice(const char* name);                                       // slot 8, 0x8023DC40
    virtual void StopVoice();                                                       // slot 9, 0x8023DDA8, Voice__Stop
    virtual int IsVoicePlaying();                                                   // slot 10, 0x8023DDE4, Voice__IsPlaying
};
SIZE_CHECK(CActorSoundEmitter, 0x10);

#endif

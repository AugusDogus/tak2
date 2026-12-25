// SfxPlayer, the owner of a set of sound effects: makes, starts, changes and stops its voices.
#define OWNS_80264854
#include "game/functions.h"
#include "game/sound.h"

extern "C" Voice* SfxPlayer__GetVoice(SfxPlayer* self, VoiceHandle* handle);

static inline Voice* FirstVoice(SfxPlayer* player) { return (Voice*)SoundGroup__FirstVoiceForPlayer(player->group, player); }
static inline Voice* NextVoice(SfxPlayer* player, Voice* voice)
{
    return (Voice*)SoundGroup__NextVoiceForPlayer(player->group, player, voice);
}

// Makes a voice for a sound of the loaded banks, 0 if there is none. It is silent until SfxPlayer__StartVoice.
extern "C" VoiceHandle* SfxPlayer__CreateVoiceForSound(SfxPlayer* self, const char* name)
{
    GP(SoundBank) bank = 0;
    SoundDef* def = self->driver->FindSound(name, &bank);
    if (!def) return 0;
    Voice* voice = (Voice*)SoundGroup__CreateVoice(self->group, self, def);
    if (!voice) return 0;
    return (VoiceHandle*)Voice__GetHandle(voice);
}

extern "C" {

// Sets the volume of a voice. This and the next functions return 0 if the voice is gone.
int SfxPlayer__SetVoiceVolume(SfxPlayer* self, VoiceHandle* handle, float volume)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice__SetVolume(voice, volume);
    return 1;
}

// Sets the pitch of a voice in semitones.
int SfxPlayer__SetVoicePitch(SfxPlayer* self, VoiceHandle* handle, float pitch)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice__SetPitch(voice, pitch);
    return 1;
}

// Despite its name: sets the levels, 0 to 1, that go to the reverb and directly to the output.
int SfxPlayer__SetVoiceVolumeAndPitch(SfxPlayer* self, VoiceHandle* handle, float reverb, float dry)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    if (!voice) return 0;
    Voice__SetEffectSend(voice, reverb, dry);
    return 1;
}

int SfxPlayer__StartVoice(SfxPlayer* self, VoiceHandle* handle)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    if (!voice || !SoundGroup__StartVoice(self->group, voice)) return 0;
    voice->PlayChannel(self->driver->GetTime());
    return 1;
}

// Whether the voice still exists and belongs to the player.
int SfxPlayer__HasVoice(SfxPlayer* self, VoiceHandle* handle) { return SfxPlayer__GetVoice(self, handle) != 0; }

// Whether the voice plays a looped sample.
int SfxPlayer__IsVoiceLooped(SfxPlayer* self, VoiceHandle* handle)
{
    Voice* voice = SfxPlayer__GetVoice(self, handle);
    return voice ? Voice__IsLooped_8026849C(voice) : 0;
}

// Stops the voice, deletes its handle and clears the caller's pointer to it. Returns nothing.
int SfxPlayer__StopVoice(SfxPlayer* self, GP(VoiceHandle)* handle)
{
    Voice* voice = SfxPlayer__GetVoice(self, *handle);
    if (voice) Voice__StopChannel(voice);
    delete *handle;
    *handle = 0;
}

// Returns nothing.
int SfxPlayer__StopAllVoices(SfxPlayer* self)
{
    for (Voice* voice = FirstVoice(self); voice; voice = NextVoice(self, voice)) Voice__StopChannel(voice);
}

}

// Closes the player: it is done when its last voice ends. 0 if it was closed already.
int SfxPlayer::Activate()
{
    if (state != kPlayerOpen) return 0;
    state = kPlayerFinishing;
    return 1;
}

extern "C" int SfxPlayer__IsFinishing(SfxPlayer* self) { return self->state == kPlayerFinishing; }

extern "C" int SfxPlayer__IsDone(SfxPlayer* self) { return self->state == kPlayerDone; }

// A closed player is done once all its voices have finished or play a looped sample.
void SfxPlayer::Update()
{
    if (state != kPlayerFinishing) return;
    int done = 1;
    for (Voice* voice = FirstVoice(this); voice && done; voice = NextVoice(this, voice)) {
        if (!Voice__IsFinished(voice) && !Voice__IsLooped_8026849C(voice)) done = 0;
    }
    if (done) state = kPlayerDone;
}

// The voice of a handle, 0 if it is gone or belongs to another player.
extern "C" Voice* SfxPlayer__GetVoice(SfxPlayer* self, VoiceHandle* handle)
{
    if (!handle) return 0;
    Voice* voice = (Voice*)VoiceHandle__GetVoice(handle);
    if (!voice) return 0;
    if ((SfxPlayer*)Voice__GetPlayer(voice) != self) return 0;
    return voice;
}

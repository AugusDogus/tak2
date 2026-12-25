// Voice, one started sound of a player: starting, stopping, pausing, and handing volume, pitch and effects to its channel.
#define OWNS_802684E0
#include "game/functions.h"
#include "game/sound.h"

extern "C" {
void Voice__ScheduleRetry(Voice* self, int now);
void Voice__StopChannel(Voice* self);
void Voice__StopForRestart(Voice* self);
}

// Takes the channel away for another voice; this one may start again later.
extern "C" void Voice__Reclaim(Voice* self, int now)
{
    if (self->channel) {
        SoundChannel__Stop(self->channel, 1);
        SoundChannel* channel = self->channel;
        SoundChannel__Release(channel->sample, channel);
        self->channel = 0;
    }
    self->state = kVoiceStopped;
    Voice__ScheduleRetry(self, now);
}

// Time (ms) at which a looped voice without a channel tries to start again; other voices never do.
extern "C" U32 Voice__GetNextRetry(Voice* self)
{
    if (self->looped) return self->nextRetry;
    return -1;
}

// Schedules the next try after a random part, at least half, of the retry delay.
extern "C" void Voice__ScheduleRetry(Voice* self, int now)
{
    int delay = self->retryDelay;
    now += Random__IntRange((unsigned)delay >> 1, delay);
    self->nextRetry = now;
}

extern "C" int Voice__IsFinished(Voice* self) { return self->state == kVoiceFinished; }

// Ends the voice for good.
extern "C" void Voice__StopChannel(Voice* self)
{
    if (self->channel) {
        SoundChannel__Stop(self->channel, 1);
        SoundChannel* channel = self->channel;
        SoundChannel__Release(channel->sample, channel);
        self->channel = 0;
    }
    self->state = kVoiceFinished;
}

int Voice::Start()
{
    RandomizeVariation();
    return 1;
}

extern "C" U32 Voice__GetStartTime(Voice* self) { return self->startTime; }

extern "C" U32 Voice__GetNextUpdate(Voice* self) { return self->nextUpdate; }

// Ends a voice that is not looped once its channel has played to the end.
void Voice::Update(unsigned now)
{
    if (oneShot && now >= startTime && !paused && state == kVoicePlaying) {
        if (!SoundChannel__IsPlaying(channel)) Voice__StopChannel(this);
    }
}

extern "C" void Voice__SetVolume(Voice* self, float volume)
{
    self->volume = Clamp(volume, 0.0f, 1.0f);
    self->ApplyVolume();
}

extern "C" float Voice__GetVolume(Voice* self) { return self->ComputeVolume(); }

extern "C" void Voice__SetEffectSend(Voice* self, float reverb, float dry)
{
    self->reverb = ClampN(reverb, 0.0f, 1.0f);
    self->dry = ClampN(dry, 0.0f, 1.0f);
    self->ApplyEffectSend();
}

// pitch is in semitones.
extern "C" void Voice__SetPitch(Voice* self, float pitch)
{
    self->pitch = pitch;
    self->ApplyPitch();
}

extern "C" void Voice__SetHandle(Voice* self, VoiceHandle* handle) { self->handle = handle; }

extern "C" VoiceHandle* Voice__GetHandle(Voice* self) { return self->handle; }

// Starts the channel, from the beginning if it was playing; 0 without a channel.
int Voice::PlayChannel(int now)
{
    if (state == kVoiceFinished || !channel) {
        nextUpdate = 0;
        return 0;
    }
    if (state == kVoicePlaying) Voice__StopForRestart(this);
    state = kVoicePlaying;
    ApplyAll();
    startTime = now + fn_80262948((int)(SoundChannel*)channel);
    if (oneShot) nextUpdate = startTime;
    SoundChannel__Start((char*)(SoundChannel*)channel, Voice__IsLooped_8026849C(this));
    return 1;
}

// Stops the sound but keeps the channel.
extern "C" void Voice__StopForRestart(Voice* self)
{
    if (self->state == kVoicePlaying) {
        if (self->channel) SoundChannel__Stop(self->channel, 1);
        self->state = kVoiceStopped;
    }
}

extern "C" void Voice__Pause(Voice* self)
{
    if (self->state == kVoicePlaying) SoundChannel__Pause(self->channel);
    self->paused = 1;
}

extern "C" void Voice__Resume(Voice* self)
{
    if (self->state == kVoicePlaying) SoundChannel__Resume(self->channel);
    self->paused = 0;
}

extern "C" int Voice__IsPaused(Voice* self) { return self->paused; }

extern "C" int Voice__IsOneShot(Voice* self) { return self->oneShot; }

extern "C" int Voice__IsLooped_802689FC(Voice* self) { return self->looped; }

// A locked voice never loses its channel to another one.
extern "C" int Voice__IsLocked(Voice* self) { return self->locked > 0; }

// Picks volume and pitch from the ranges of the sound.
void Voice::RandomizeVariation()
{
    randomVolume = SoundDef__RandomVolume(def);
    randomPitch = SoundDef__RandomPitch((char*)(SoundDef*)def);
}

float Voice::ComputeVolume()
{
    return ClampN(SfxPlayer__GetVolume(player) * randomVolume * volume, 0.0f, 1.0f);
}

float Voice::ComputePitch() { return SfxPlayer__GetPitch(player) + randomPitch + pitch; }

void Voice::ApplyVolume()
{
    if (channel) SoundChannel__SetVolume(channel, ComputeVolume());
}

// The channel can only switch the sends on or off, so small differences do not count.
void Voice::ApplyEffectSend()
{
    if (channel) {
        if (__builtin_fabsf(channel->ReverbSend() - reverb) >= 1e-07f || __builtin_fabsf(channel->DrySend() - dry) >= 1e-07f)
            SoundChannel__SetEffectSend((char*)(SoundChannel*)channel, reverb, dry);
    }
}

void Voice::ApplyPitch()
{
    if (channel) SoundChannel__SetPitch(channel, ComputePitch());
}

void Voice::ApplyAll()
{
    ApplyVolume();
    ApplyEffectSend();
    ApplyPitch();
}

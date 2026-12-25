// Voice, one started sound of a player: starting, stopping, pausing, and handing volume, pitch and effects to its channel.
#define OWNS_802684E0
#include "game/functions.h"
#include "game/sound.h"

extern "C" {
void fn_80268564(Voice* self, int now);
void Voice__StopChannel(Voice* self);
void Voice__StopForRestart(Voice* self);
}

// Takes the channel away for another voice; this one may start again later.
extern "C" void Voice__Reclaim(Voice* self, int now)
{
    if (self->channel) {
        fn_80262554(self->channel, 1);
        SoundChannel* channel = self->channel;
        SoundChannel__Release(channel->sample, channel);
        self->channel = 0;
    }
    self->state = kVoiceStopped;
    fn_80268564(self, now);
}

// Time (ms) at which a looped voice without a channel tries to start again; other voices never do.
extern "C" U32 fn_80268548(Voice* self)
{
    if (self->looped) return self->nextRetry;
    return -1;
}

// Schedules the next try after a random part, at least half, of the retry delay.
extern "C" void fn_80268564(Voice* self, int now)
{
    int delay = self->retryDelay;
    now += fn_8020CB54((unsigned)delay >> 1, delay);
    self->nextRetry = now;
}

extern "C" int fn_802685A8(Voice* self) { return self->state == kVoiceFinished; }

// Ends the voice for good.
extern "C" void Voice__StopChannel(Voice* self)
{
    if (self->channel) {
        fn_80262554(self->channel, 1);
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

extern "C" U32 fn_8026864C(Voice* self) { return self->startTime; }

extern "C" U32 fn_80268654(Voice* self) { return self->nextUpdate; }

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

extern "C" float fn_80268734(Voice* self) { return self->ComputeVolume(); }

extern "C" void fn_80268768(Voice* self, float reverb, float dry)
{
    self->reverb = ClampN(reverb, 0.0f, 1.0f);
    self->dry = ClampN(dry, 0.0f, 1.0f);
    self->ApplyEffectSend();
}

// pitch is in semitones.
extern "C" void fn_8026880C(Voice* self, float pitch)
{
    self->pitch = pitch;
    self->ApplyPitch();
}

extern "C" void fn_80268844(Voice* self, VoiceHandle* handle) { self->handle = handle; }

extern "C" VoiceHandle* fn_8026884C(Voice* self) { return self->handle; }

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
    SoundChannel__Start((char*)(SoundChannel*)channel, fn_8026849C(this));
    return 1;
}

// Stops the sound but keeps the channel.
extern "C" void Voice__StopForRestart(Voice* self)
{
    if (self->state == kVoicePlaying) {
        if (self->channel) fn_80262554(self->channel, 1);
        self->state = kVoiceStopped;
    }
}

extern "C" void fn_80268964(Voice* self)
{
    if (self->state == kVoicePlaying) SoundChannel__Pause(self->channel);
    self->paused = 1;
}

extern "C" void fn_802689A8(Voice* self)
{
    if (self->state == kVoicePlaying) SoundChannel__Resume(self->channel);
    self->paused = 0;
}

extern "C" int fn_802689EC(Voice* self) { return self->paused; }

extern "C" int fn_802689F4(Voice* self) { return self->oneShot; }

extern "C" int fn_802689FC(Voice* self) { return self->looped; }

// A locked voice never loses its channel to another one.
extern "C" int fn_80268A04(Voice* self) { return self->locked > 0; }

// Picks volume and pitch from the ranges of the sound.
void Voice::RandomizeVariation()
{
    randomVolume = SoundDef__RandomVolume(def);
    randomPitch = SoundDef__RandomPitch((char*)(SoundDef*)def);
}

float Voice::ComputeVolume()
{
    return ClampN(fn_80264844(player) * randomVolume * volume, 0.0f, 1.0f);
}

float Voice::ComputePitch() { return fn_8026484C(player) + randomPitch + pitch; }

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
    if (channel) fn_802627C4(channel, ComputePitch());
}

void Voice::ApplyAll()
{
    ApplyVolume();
    ApplyEffectSend();
    ApplyPitch();
}

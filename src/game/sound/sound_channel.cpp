// Samples in ARAM and the channels that play them on a hardware voice.
#include "game/functions.h"
#include "game/sound.h"

extern "C" int SoundChannel__Start(SoundChannel* self, int highPriority)
{
    if (self->node->voice) {
        if (highPriority) AXSetVoicePriority(self->node->voice, 31);
        AXSetVoiceState(self->node->voice, kAxVoiceRun);
    }
    return 1;
}

extern "C" int SoundChannel__Stop(SoundChannel* self, int unused)
{
    if (self->node->voice) AXSetVoiceState(self->node->voice, kAxVoiceStop);
    return 1;
}

// A paused channel counts as playing.
extern "C" int SoundChannel__IsPlaying(SoundChannel* self)
{
    _AXVPB* voice = self->node->voice;
    if (!voice) return 0;
    if (!self->paused) {
        if (voice->state == kAxVoiceStop) return 0;
    }
    return 1;
}

extern "C" int SoundChannel__Pause(SoundChannel* self)
{
    if (!self->node->voice) {
        self->paused = 0;
    } else if (self->node->voice->state != kAxVoiceStop) {
        self->paused = 1;
        AXSetVoiceState(self->node->voice, kAxVoiceStop);
    }
    return 1;
}

extern "C" int SoundChannel__Resume(SoundChannel* self)
{
    if (self->paused) {
        self->paused = 0;
        _AXVPB* voice = self->node->voice;
        if (voice) {
            if (voice->Position() >= self->sample->start) AXSetVoiceState(voice, kAxVoiceRun);
        }
    }
    return 1;
}

extern "C" int SoundChannel__SetVolume(SoundChannel* self, float volume)
{
    self->volume = volume;
    if (self->node->voice) {
        int level = kMixSilence * Sound__VolumeToLogHundredths(volume * gMasterVolume) / -10000;
        MIXSetInput(self->node->voice, level);
    }
    return 1;
}

// Volumes of the MIX library in 0.1 dB, its pans from 0 to 127, and sample rates in Hz. The code above reads some of them from memory,
// the code below has their values: they are defined between the two. Those that no code uses are named by their neighbours.
const S32 kMixSilence = -904;
extern const S32 kMixFull = 0;
extern const S32 kMixPanRight = 127;
const S32 kMixPanCenter = 64;
extern const S32 kMixPanLeft = 0;
extern const S32 kMixSurroundPanCenter = 64;
const S32 kMixSurroundPanFront = 127;
extern const S32 kMaxSampleRate = 100000;
extern const S32 kMinSampleRate = 0;
extern const S32 kSoundUnusedMinus1 = -1;

// pan: -1 left, 1 right; the hardware takes 0 to 127.
extern "C" int SoundChannel__SetPan(SoundChannel* self, float pan)
{
    self->pan = pan;
    _AXVPB* voice = self->node->voice;
    if (voice) MIXSetPan(voice, (int)(pan * gSoundPanScale * 64.0f + 64.0f));
    return 1;
}

extern "C" int SoundChannel__SetVolumeAndPan(SoundChannel* self, float volume, float pan)
{
    int volumeSet = SoundChannel__SetVolume(self, volume);
    int panSet = SoundChannel__SetPan(self, pan);
    return (volumeSet != 0) & (panSet != 0);
}

static inline float PitchRatio(float semitones) { return powf(2.0f, semitones * (1.0f / 12.0f)); }
static inline int ClampRate(int rate, int lo, int hi)
{
    if (rate < lo) return lo;
    if (rate > hi) return hi;
    return rate;
}

// pitch: in semitones from the sample's own rate.
extern "C" void SoundChannel__SetPitch(SoundChannel* self, float pitch)
{
    self->pitch = pitch;
    pitch += gSoundPitchOffset;
    int base = self->sample->format.rate;
    int rate = (int)((float)base * PitchRatio(pitch));
    SoundChannel__SetSampleRate(self, ClampRate(rate, kMinSampleRate, kMaxSampleRate));
}

// rate: in Hz
extern "C" int SoundChannel__SetSampleRate(SoundChannel* self, int rate)
{
    self->sampleRate = rate;
    _AXVPB* voice = self->node->voice;
    if (voice) AXSetVoiceSrcRatio(voice, (float)rate / gSoundOutputRate);
    return 1;
}

// The hardware only switches the two paths on or off: on for a send above 0.
extern "C" int SoundChannel__SetEffectSend(SoundChannel* self, float reverb, float dry)
{
    SoundSample* sample = self->sample;
    AxVoiceNode* node = self->node;
    self->reverbOn = reverb > 0.0f;
    self->dryOn = dry > 0.0f;
    SoundDriverGcn__ApplyReverbSend(sample->ref->driver, node->voice, self->reverbOn, self->dryOn);
    return 1;
}

// Milliseconds before the sound starts.
extern "C" int SoundChannel__GetStartDelay(SoundChannel* self) { return 0; }

SoundChannel::SoundChannel(SoundSample* sample, AxVoiceNode* node)
{
    volume = 0.0f;
    pan = 64.0f;                // middle of the hardware's range, not of SoundChannel__SetPan's
    paused = 0;
    sampleRate = sample->format.rate;
    this->sample = sample;
    this->node = node;
    unk_18 = 0;
}

// A constructor without a sample. The linker dropped it, only its constants are left. The body is a guess.
SoundChannel::SoundChannel()
{
    volume = 0.0f;
    pan = 64.0f;
    paused = 0;
}

SoundChannel::~SoundChannel()
{
    SoundDriverGcn__ReleaseAxVoice(sample->ref->driver, node);
}

// Makes a stopped channel for the sample; 0 when no voice is free. The name of the sound is not used.
extern "C" SoundChannel* SoundChannel__Create(SoundSample* sample, const char* name)
{
    AxVoiceNode* node = SoundDriverGcn__AcquireAxVoice(sample->ref->driver, sample);
    if (!node) return 0;
    SoundChannel* channel = new SoundChannel(sample, node);
    if (!channel) {
        SoundDriverGcn__ReleaseAxVoice(sample->ref->driver, node);
        return 0;
    }
    if (sample->format.HasDriverChannels()) SoundDriver__LinkActiveChannel(sample->ref, channel);
    else sample->channels.AddHead(channel);
    return channel;
}

extern "C" void SoundChannel__Release(SoundSample* sample, SoundChannel* channel)
{
    sample->channels.Delete(channel);
}

extern "C" int SoundSample__PauseChannels(SoundSample* sample)
{
    for (SoundChannel* channel = sample->channels.head; channel; channel = channel->next) SoundChannel__Pause(channel);
    return 1;
}

extern "C" int SoundSample__ResumeChannels(SoundSample* sample)
{
    for (SoundChannel* channel = sample->channels.head; channel; channel = channel->next) SoundChannel__Resume(channel);
    return 1;
}

// Nibble address of the driver's silent block, behind the header byte of its first ADPCM frame.
static inline U32 SilenceAddress(SoundSampleData* self) { return (self->ref->driver->aramSilence << 1) + 2; }

// Turns the .dsp header into voice addresses and copies the decoder state.
// aram: address of the sample data in bytes; the voice counts in nibbles.
SoundSampleData::SoundSampleData(SoundDriverRef* ref, const DspAdpcmHeader* header, U32 aram, const SampleFormat* format) : ref(ref)
{
    this->format = *format;
    aram *= 2;
    start = aram;
    addr.loop = header->loop;
    addr.format = 0;
    if (header->loop) {
        addr.loopHi = (header->loopStart + aram) >> 16;
        addr.loopLo = header->loopStart + aram;
    } else {
        addr.loopHi = SilenceAddress(this) >> 16;
        addr.loopLo = SilenceAddress(this);
    }
    addr.endHi = (header->loopEnd + aram) >> 16;
    addr.endLo = header->loopEnd + aram;
    addr.curHi = (header->current + aram) >> 16;
    addr.curLo = header->current + aram;
    adpcm.coefs = header->coefs;
    adpcm.gain = header->gain;
    adpcm.predScale = header->predScale;
    adpcm.yn1 = header->yn1;
    adpcm.yn2 = header->yn2;
    adpcmLoop.predScale = header->loopPredScale;
    adpcmLoop.yn1 = header->loopYn1;
    adpcmLoop.yn2 = header->loopYn2;
}

SoundSampleData::~SoundSampleData() {}

// The linker dropped the function here, only its strings are left. The body is a guess: the texts of errors, of the PlayStation 2 to
// judge by the IOP, its processor for input and output.
const char* SoundDriver__Dropped(int error)
{
    switch (error) {
    case 0: return "The request completed successfully.";
    case 1: return "Can't initialize sound system.";
    case 2: return "Can't initialize IOP.";
    case 3: return "Setting core volume.";
    case 4: return "Can't initialzie IOP heap.";
    }
    return "Unknown error code.";
}

// Samples in ARAM and the channels that play them on a hardware voice.
#define OWNS_8026184C
#include "game/functions.h"
#include "game/sound.h"
#include "game/offset.h"

enum { kVoiceStateStop = 0, kVoiceStateRun = 1 };           // of AXSetVoiceState

extern "C" {
extern char lbl_80382728[];                                 // vtable of SoundSampleData
extern F32 lbl_80405790;                                    // output rate, 32000 Hz
extern F32 lbl_8040579C;                                    // semitones added to every pitch
extern F32 lbl_804057A0;                                    // scale of the pan, set by SoundDriver__SetOutputModeGain
extern S32 lbl_804070A8;                                    // 0x10: format flag of samples whose channels the driver keeps
extern S32 lbl_804070BC;                                    // 0x10007: default format flags
extern S32 lbl_804070D0;                                    // -904: silence, in 0.1 dB

// Defined in sound_driver_gcn.cpp or further down.
AxVoiceNode* SoundDriver__AcquireAxVoice(SoundDriverGcn* driver, SoundSampleData* sample);
int SoundDriver__ApplyReverbSend(SoundDriverGcn* driver, _AXVPB* voice, int reverb, int dry);
void SoundDriver__ReleaseAxVoice(SoundDriverGcn* driver, AxVoiceNode* node);
void SoundDriver__LinkActiveChannel(SoundDriverRef* ref, SoundChannel* channel);
int SoundChannel__SetSampleRate(SoundChannel* self, int rate);
}

// The library functions with their real types.
void SetPan(_AXVPB* voice, int pan) asm("MIXSetPan");
int SetSrcRatio(_AXVPB* voice, float ratio) asm("AXSetVoiceSrcRatio");

static inline U16 VoiceStateOf(_AXVPB* voice) { return OFF(U16, voice, 0x146); }        // pb.state

extern "C" int SoundChannel__Start(SoundChannel* self, int highPriority)
{
    if (self->node->voice) {
        if (highPriority) AXSetVoicePriority(self->node->voice, 31);
        AXSetVoiceState(self->node->voice, kVoiceStateRun);
    }
    return 1;
}

extern "C" int SoundChannel__Stop(SoundChannel* self)
{
    if (self->node->voice) AXSetVoiceState(self->node->voice, kVoiceStateStop);
    return 1;
}

// A paused channel counts as playing.
extern "C" int SoundChannel__IsPlaying(SoundChannel* self)
{
    _AXVPB* voice = self->node->voice;
    if (!voice) return 0;
    if (!self->paused) {
        if (VoiceStateOf(voice) == kVoiceStateStop) return 0;
    }
    return 1;
}

extern "C" int SoundChannel__Pause(SoundChannel* self)
{
    if (!self->node->voice) {
        self->paused = 0;
    } else if (VoiceStateOf(self->node->voice) != kVoiceStateStop) {
        self->paused = 1;
        AXSetVoiceState(self->node->voice, kVoiceStateStop);
    }
    return 1;
}

extern "C" int SoundChannel__Resume(SoundChannel* self)
{
    if (self->paused) {
        self->paused = 0;
        _AXVPB* voice = self->node->voice;
        if (voice) {
            U32 pos = OFF(U32, voice, 0x1B2);               // pb.addr.currentAddressHi, Lo
            if (pos >= self->sample->start) AXSetVoiceState(voice, kVoiceStateRun);
        }
    }
    return 1;
}

extern "C" int SoundChannel__SetVolume(SoundChannel* self, float volume)
{
    self->volume = volume;
    if (self->node->voice) {
        int mix = lbl_804070D0 * Sound__VolumeToLogHundredths(volume * gMasterVolume) / -10000;
        MIXSetInput(self->node->voice, mix);
    }
    return 1;
}

// pan: -1 left, 1 right; the hardware takes 0 to 127.
extern "C" int SoundChannel__SetPan(SoundChannel* self, float pan)
{
    self->pan = pan;
    _AXVPB* voice = self->node->voice;
    if (voice) SetPan(voice, (int)(pan * lbl_804057A0 * 64.0f + 64.0f));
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
    pitch += lbl_8040579C;
    int base = self->sample->format.rate;
    int rate = (int)((float)base * PitchRatio(pitch));
    SoundChannel__SetSampleRate(self, ClampRate(rate, 0, 100000));
}

// rate: in Hz
extern "C" int SoundChannel__SetSampleRate(SoundChannel* self, int rate)
{
    self->sampleRate = rate;
    _AXVPB* voice = self->node->voice;
    if (voice) SetSrcRatio(voice, (float)rate / lbl_80405790);
    return 1;
}

// The hardware only switches the two paths on or off: on for a send above 0.
extern "C" int SoundChannel__SetEffectSend(SoundChannel* self, float reverb, float dry)
{
    SoundSample* sample = self->sample;
    AxVoiceNode* node = self->node;
    self->reverbOn = reverb > 0.0f;
    self->dryOn = dry > 0.0f;
    SoundDriver__ApplyReverbSend(sample->ref->driver, node->voice, self->reverbOn, self->dryOn);
    return 1;
}

extern "C" int fn_80262948() { return 0; }

extern "C" SoundChannel* SoundChannel__Construct(SoundChannel* self, SoundSample* sample, AxVoiceNode* node)
{
    self->volume = 0.0f;
    self->pan = 64.0f;          // middle of the hardware's range, not of SoundChannel__SetPan's
    self->paused = 0;
    self->sampleRate = sample->format.rate;
    self->sample = sample;
    self->node = node;
    self->unk_18 = 0;
    return self;
}

SoundChannel::~SoundChannel()
{
    SoundDriver__ReleaseAxVoice(sample->ref->driver, node);
}

// Makes a stopped channel for the sample; 0 when no voice is free.
extern "C" SoundChannel* SoundChannel__Create(SoundSample* sample)
{
    AxVoiceNode* node = SoundDriver__AcquireAxVoice(sample->ref->driver, sample);
    if (!node) return 0;
    SoundChannel* channel = SoundChannel__Construct((SoundChannel*)::operator new(sizeof(SoundChannel)), sample, node);
    if (!channel) {
        SoundDriver__ReleaseAxVoice(sample->ref->driver, node);
        return 0;
    }
    if (SoundFlags__Test(&sample->format, lbl_804070A8)) SoundDriver__LinkActiveChannel(sample->ref, channel);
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

// SoundSampleData as its constructor sees it: the store of the vtable must be one to a member.
struct SampleVtable {
    char members[0x50];
    GP(char) vtable;
};

// Nibble address of the driver's silent block, behind the header byte of its first ADPCM frame.
static inline U32 SilenceAddress(SoundSampleData* self) { return (self->ref->driver->aramSilence << 1) + 2; }

// Turns the .dsp header into voice addresses and copies the decoder state.
// aram: address of the sample data in bytes; the voice counts in nibbles.
extern "C" SoundSampleData* SoundSampleData__Construct(SoundSampleData* self, SoundDriverRef* ref, const DspAdpcmHeader* header, U32 aram, const SampleFormat* format)
{
    ((SampleVtable*)self)->vtable = lbl_80382728;
    self->ref = ref;
    self->format.Set(lbl_804070BC, 22050);
    self->format = *format;
    aram *= 2;
    self->start = aram;
    self->addr.loop = header->loop;
    self->addr.format = 0;
    if (header->loop) {
        self->addr.loopHi = (header->loopStart + aram) >> 16;
        self->addr.loopLo = header->loopStart + aram;
    } else {
        self->addr.loopHi = SilenceAddress(self) >> 16;
        self->addr.loopLo = SilenceAddress(self);
    }
    self->addr.endHi = (header->loopEnd + aram) >> 16;
    self->addr.endLo = header->loopEnd + aram;
    self->addr.curHi = (header->current + aram) >> 16;
    self->addr.curLo = header->current + aram;
    self->coefs = header->coefs;
    self->gain = header->gain;
    self->predScale = header->predScale;
    self->yn1 = header->yn1;
    self->yn2 = header->yn2;
    self->loopPredScale = header->loopPredScale;
    self->loopYn1 = header->loopYn1;
    self->loopYn2 = header->loopYn2;
    return self;
}

SoundSampleData::~SoundSampleData() {}

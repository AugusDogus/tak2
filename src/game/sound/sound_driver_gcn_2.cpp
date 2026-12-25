// The GameCube sound driver: output mode, streams, samples in ARAM, reverb, hardware voices and the audio interrupt.
#include "game/functions.h"
#include "game/sound.h"
#include "game/offset.h"

enum { kSoundModeMono = 0, kSoundModeStereo = 1 };          // of OSSetSoundMode and MIXSetSoundMode

extern "C" {
extern char lbl_80382710[];                                 // vtable of SoundSample
extern ReverbSettings lbl_803A8A04[24];                       // by EaxEnvironment
extern AxVoiceSrc lbl_803A89F4;
extern F32 lbl_80405790;                                    // output rate, 32000 Hz
extern F32 lbl_804057A0;                                    // scale of the pan
extern S32 lbl_804070D0;                                    // -904: silence, in 0.1 dB
extern S32 lbl_804070DC;                                    // 64: pan in the middle
extern S32 lbl_804070E8;                                    // 127: surround pan at the front

void DCStoreRange(void* start, int size);
void DCInvalidateRange(void* start, int size);
int OSEnableInterrupts();
void OSRestoreInterrupts(int enabled);
}

inline void* operator new(unsigned, void* at) { return at; }

static inline void SetRatio(AxVoiceSrc& src, float ratio)
{
    U32 fixed = (U32)(ratio * 65536.0f);
    src.ratioHi = fixed >> 16;
    src.ratioLo = fixed;
}

// Volume (0 to 1) in 0.1 dB, the unit of the MIX library.
static inline int VolumeToMix(float volume) { return lbl_804070D0 * Sound__VolumeToLogHundredths(volume) / -10000; }

int SoundDriverGcn::SetOutputMode(int mode)
{
    if (!SoundDriver::SetOutputMode(mode)) return 0;
    SoundDriver__SetOutputModeGain(outputMode);
    if (mode == 0) {
        OSSetSoundMode(kSoundModeMono);
        MIXSetSoundMode(kSoundModeMono);
    } else {
        OSSetSoundMode(kSoundModeStereo);
        MIXSetSoundMode(kSoundModeStereo);
    }
    return 1;
}

static inline bool InRange(int i, int last)
{
    if (i >= 0 && i <= last) return true;
    return false;
}

int SoundDriverGcn::SupportsOutputMode(int mode)
{
    return InRange(mode, 1);
}

int SoundDriverGcn::GetMaxChannels() { return 45; }

// Deletes the channels that have ended.
void SoundDriverGcn::Update()
{
    SoundDriver::Update();
    SoundChannel* next;
    for (SoundChannel* channel = channels.head; channel; channel = next) {
        next = channel->next;
        if (!SoundChannel__IsPlaying(channel)) {
            channels.Delete(channel);
            delete channel;             // a second time if the list owned its channels
        }
    }
}

// Looks for the stream as .dsp and as .adp file.
int SoundDriverGcn::StreamExists(const char* name)
{
    char path[256];
    const char* dir = "stream\\";
    Path__BuildWithExtension(path, dir, name, GetAxStreamExtension());
    if (File__Exists_801B8BE8(path) != 0) return 1;
    Path__BuildWithExtension(path, dir, name, GetDvdStreamExtension());
    return File__Exists_801B8BE8(path);
}

// ax: decoded by a hardware voice (.dsp) instead of the disc hardware (.adp). 0 if the file cannot be opened.
Stream* SoundDriverGcn::OpenStream(const char* name, SampleFormat* format, int looped, int ax)
{
    char path[256];
    Stream* stream;
    if (ax) {
        Path__BuildWithExtension(path, GetStreamDirectory(), name, GetAxStreamExtension());
        axStream = AxStream__Construct_80263604((AxStream*)::operator new(sizeof(AxStream)), name, path, looped);
        stream = axStream;
        axStream->driver = this;
    } else {
        Path__BuildWithExtension(path, GetStreamDirectory(), name, GetDvdStreamExtension());
        stream = DvdStream__Construct_802630E8((DvdStream*)::operator new(sizeof(DvdStream)), path, looped);
    }
    if (!stream->opened) {
        delete stream;
        if (ax) axStream = 0;
        return 0;
    }
    return stream;
}

// Copies the sample data behind the .dsp header to the top of the used ARAM. Two samples to a byte.
SoundSample* SoundDriverGcn::CreateSample(SoundBank* bank, void* data, int size)
{
    DspAdpcmHeader* header = (DspAdpcmHeader*)data;
    void* samples = header + 1;
    unsigned length = (header->nibbleCount + 1) >> 1;
    length = (length + 0x1F) & ~0x1F;
    DCStoreRange(samples, length);
    DCInvalidateRange(samples, length);
    int aram = aramTop;
    aramTop = aram + length;
    ARStartDMA(0, samples, aram, length);
    SampleFormat format;
    format.Set(7, 22050);
    SoundDriver__InitSampleFormat(&format, header);
    SoundSample* sample = (SoundSample*)::operator new(sizeof(SoundSample));
    SoundSampleData__Construct(sample, ref, header, aram, &format);
    OFF(void*, sample, 0x50) = lbl_80382710;
    new (&sample->channels) List<SoundChannel>;
    while (ARGetDMAStatus()) {}
    return sample;
}

void SoundDriverGcn::PauseChannels()
{
    SoundDriver::PauseChannels();
    for (SoundChannel* channel = channels.head; channel; channel = channel->next) SoundChannel__Pause(channel);
}

void SoundDriverGcn::ResumeChannels()
{
    SoundDriver::ResumeChannels();
    for (SoundChannel* channel = channels.head; channel; channel = channel->next) SoundChannel__Resume(channel);
}

SoundBank* SoundDriverGcn::CreateBank()
{
    return SoundBankGcn__Construct_80263E80((SoundBankGcn*)::operator new(sizeof(SoundBankGcn)), this);
}

// Gives back the ARAM of the bank and of all banks loaded after it.
void SoundDriverGcn::DestroyBank(SoundBank* bank)
{
    aramTop = ((SoundBankGcn*)bank)->aramMark;
    delete bank;
}

int SoundDriverGcn::SetReverbEnvironment(int env, float gain)
{
    reverbGain = gain;
    int old = reverbEnvironment;
    if (old != env) {
        if (old) {
            AXRegisterAuxACallback(0, 0);
            AXFXReverbStdShutdown(&reverb);
        }
        reverbEnvironment = env;
        if (!env) return 1;
        SoundDriver__LoadReverbPreset(this);
        AXFXReverbStdInit(&reverb);
        AXRegisterAuxACallback(SoundDriver__ReverbCallback, &reverb);
    }
    return 1;
}

// reverb, dry: whether the voice is heard through the reverb and directly.
extern "C" int SoundDriver__ApplyReverbSend(SoundDriverGcn* self, _AXVPB* voice, int reverb, int dry)
{
    if (voice) {
        if (self->reverbEnvironment == 0) {
            MIXSetAuxA(voice, lbl_804070D0);
        } else {
            if (reverb) MIXSetAuxA(voice, VolumeToMix(self->reverbGain));
            else MIXSetAuxA(voice, lbl_804070D0);
            if (dry == 0) MIXSetInput(voice, lbl_804070D0);
        }
    }
    return 1;
}

extern "C" void SoundDriver__LoadReverbPreset(SoundDriverGcn* self)
{
    int env = self->reverbEnvironment;
    self->reverb.tempDisable = 0;
    self->reverb.settings.coloration = lbl_803A8A04[env].coloration;
    self->reverb.settings.mix = lbl_803A8A04[env].mix;
    self->reverb.settings.time = lbl_803A8A04[env].time;
    self->reverb.settings.damping = lbl_803A8A04[env].damping;
    self->reverb.settings.preDelay = lbl_803A8A04[env].preDelay;
}

// Takes a free voice and sets it up for a sample; 0 when none is available.
extern "C" AxVoiceNode* SoundDriver__AcquireAxVoice(SoundDriverGcn* self, SoundSampleData* sample)
{
    AxVoiceSrc unused;                          // the original has it too
    AxVoiceNode* node = self->freeNodes.Next(0);
    if (!node) return 0;
    _AXVPB* voice = AXAcquireVoice(1, SoundDriver__AxVoiceLostCallback, node);
    if (!voice) return 0;
    self->freeNodes.Remove(node);
    node->voice = voice;
    SetRatio(lbl_803A89F4, (float)(U32)sample->format.rate / lbl_80405790);
    MIXInitChannel(voice, 1, VolumeToMix(SoundDriver__GetMasterVolume()), lbl_804070D0, lbl_804070D0, lbl_804070DC, lbl_804070E8, 0);
    AXSetVoiceAddr(voice, &sample->addr);
    AXSetVoiceSrcType(voice, 1);
    AXSetVoiceSrc(voice, &lbl_803A89F4);
    AXSetVoiceAdpcm(voice, &sample->adpcm);
    AXSetVoiceAdpcmLoop(voice, &sample->adpcmLoop);
    AXSetVoiceState(voice, kAxVoiceStop);
    self->usedNodes.AddHead(node);
    return node;
}

extern "C" void SoundDriver__ReleaseAxVoice(SoundDriverGcn* self, AxVoiceNode* node)
{
    _AXVPB* voice = node->voice;
    if (voice) {
        MIXReleaseChannel(voice);
        AXFreeVoice(voice);
        node->voice = 0;
    }
    self->usedNodes.Remove(node);
    self->freeNodes.AddHead(node);
}

extern "C" void SoundDriver__LinkActiveChannel(SoundDriverRef* ref, SoundChannel* channel)
{
    ref->driver->channels.AddTail(channel);
}

// Called by the AX library for each audio frame (5 ms). Refills the half of the stream buffer that the voice has left
// and counts how far the voice has come, in nibbles.
extern "C" void SoundDriver__AxFrameCallback()
{
    int enabled = OSEnableInterrupts();
    MIXUpdateSettings();
    if (lbl_80405794) {
        AxStream* stream = lbl_80405794->axStream;
        if (stream) {
            _AXVPB* voice = stream->voice;
            int state = 0;
            U32 pos = voice->Position();
            if (voice) state = voice->state;
            if (state == kAxVoiceRun) {
                if (pos < stream->voicePos) {
                    if (stream->buffers[1].finished) stream->playing = 0;
                    AxStream__UploadBuffer(&stream->buffers[1]);
                } else {
                    U32 middle = (U32)stream->buffers[1].aram * 2;
                    if (pos >= middle && stream->voicePos < middle) {
                        if (stream->buffers[0].finished) stream->playing = 0;
                        AxStream__UploadBuffer(&stream->buffers[0]);
                    }
                }
            }
            if (state == kAxVoiceRun) {
                U32 last = stream->voicePos;
                int played;
                int total;
                if (pos < last) {
                    // The voice has wrapped around. Bug of the original: aram and 0x8000 are in bytes, the positions in nibbles.
                    played = stream->buffers[0].aram;
                    total = stream->position;
                    played = pos - played;
                    played += 0x8000;
                    played -= last;
                } else {
                    total = stream->position;
                    played = pos - last;
                }
                total += played;
                stream->position = total;
            }
            stream->voicePos = pos;
        }
    }
    OSRestoreInterrupts(enabled);
}

// Called by the AX library when it takes a voice away for one with a higher priority.
extern "C" void SoundDriver__AxVoiceLostCallback(_AXVPB* voice)
{
    AxVoiceNode* node = (AxVoiceNode*)voice->userContext;
    MIXReleaseChannel(voice);
    AXFreeVoice(voice);
    node->voice = 0;
}

extern "C" void SoundDriver__SetMasterVolume(float volume)
{
    gMasterVolume = Clamp(volume, 0.0f, 1.0f);
}

extern "C" float SoundDriver__GetMasterVolume() { return gMasterVolume; }

// Sets how far a pan moves a sound to the side: not at all in mono, and to the other side in mode 2.
extern "C" void SoundDriver__SetOutputModeGain(int mode)
{
    switch (mode) {
    case 0:
        lbl_804057A0 = 0.0f;
        break;
    case 1:
    case 3:
    case 4:
        lbl_804057A0 = 1.0f;
        break;
    case 2:
        lbl_804057A0 = -1.0f;
        break;
    }
}

// SoundDriverGcn, continued from sound_driver_gcn.cpp: output mode, streams, samples in ARAM, reverb, hardware voices and the audio interrupt.
#include "game/functions.h"
#include "game/sound.h"

enum { kSoundModeMono = 0, kSoundModeStereo = 1 };          // of OSSetSoundMode and MIXSetSoundMode

extern "C" {
extern const S32 kMixPanCenter;                                    // 64: pan in the middle
extern const S32 kMixSurroundPanFront;                                    // 127: surround pan at the front

void DCStoreRange(void* start, unsigned size);
void DCInvalidateRange(void* start, unsigned size);
int OSEnableInterrupts();
void OSRestoreInterrupts(int enabled);
}

AxVoiceSrc gAxVoiceSrc = { 1, 0, 0, { 0, 0, 0, 0 } };       // scratch for AXSetVoiceSrc

ReverbSettings gReverbPresets[24] = {                       // by EaxEnvironment: coloration, mix, time, damping, delay
    { 0.1f, 0.0f, 0.01f, 0.0f, 0.0f },      // kEaxNone
    { 0.1f, 0.0f, 0.01f, 0.0f, 0.0f },      // 1, no name
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxPaddedCell
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxRoom
    { 0.52f, 0.7f, 0.51f, 0.34f, 0.01f },   // kEaxBathroom
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxLivingRoom
    { 0.83f, 0.5f, 0.51f, 1.0f, 0.01f },    // kEaxStoneRoom
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxAuditorium
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxConcertHall
    { 0.96f, 0.6f, 2.86f, 0.73f, 0.07f },   // kEaxCave
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxArena
    { 0.95f, 0.6f, 1.86f, 0.56f, 0.05f },   // kEaxHangar
    { 1.0f, 0.87f, 0.16f, 1.0f, 0.0f },     // kEaxCarpetedHallway
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxHallway
    { 0.96f, 0.35f, 1.96f, 0.73f, 0.03f },  // kEaxStoneCorridor
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxAlley
    { 0.81f, 1.0f, 0.51f, 0.75f, 0.03f },   // kEaxForest
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxCity
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxMountains
    { 0.83f, 0.41f, 0.51f, 0.85f, 0.02f },  // kEaxQuarry
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxPlain
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxParkingLot
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxSewerPipe
    { 0.1f, 0.0f, 0.01f, 0.1f, 0.0f },      // kEaxUnderwater
};

static inline void SetRatio(AxVoiceSrc& src, float ratio)
{
    U32 fixed = (U32)(ratio * 65536.0f);
    src.ratioHi = fixed >> 16;
    src.ratioLo = fixed;
}

// Volume (0 to 1) in 0.1 dB, the unit of the MIX library.
static inline int MixerInput(float volume) { return kMixSilence * Sound__VolumeToLogHundredths(volume) / -10000; }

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
        axStream = new AxStream(name, path, looped);
        stream = axStream;
        axStream->driver = this;
    } else {
        Path__BuildWithExtension(path, GetStreamDirectory(), name, GetDvdStreamExtension());
        stream = new DvdStream(path, looped);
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
    SoundSample* sample = new SoundSample(ref, header, aram, &format);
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
    return new SoundBankGcn(this);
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
        SoundDriverGcn__LoadReverbPreset(this);
        AXFXReverbStdInit(&reverb);
        AXRegisterAuxACallback(SoundDriver__ReverbCallback, &reverb);
    }
    return 1;
}

// reverb, dry: whether the voice is heard through the reverb and directly.
extern "C" int SoundDriverGcn__ApplyReverbSend(SoundDriverGcn* self, _AXVPB* voice, int reverb, int dry)
{
    if (voice) {
        if (self->reverbEnvironment == 0) {
            MIXSetAuxA(voice, kMixSilence);
        } else {
            if (reverb) MIXSetAuxA(voice, MixerInput(self->reverbGain));
            else MIXSetAuxA(voice, kMixSilence);
            if (dry == 0) MIXSetInput(voice, kMixSilence);
        }
    }
    return 1;
}

extern "C" void SoundDriverGcn__LoadReverbPreset(SoundDriverGcn* self)
{
    int env = self->reverbEnvironment;
    self->reverb.tempDisable = 0;
    self->reverb.settings.coloration = gReverbPresets[env].coloration;
    self->reverb.settings.mix = gReverbPresets[env].mix;
    self->reverb.settings.time = gReverbPresets[env].time;
    self->reverb.settings.damping = gReverbPresets[env].damping;
    self->reverb.settings.preDelay = gReverbPresets[env].preDelay;
}

// Takes a free voice and sets it up for a sample; 0 when none is available.
extern "C" AxVoiceNode* SoundDriverGcn__AcquireAxVoice(SoundDriverGcn* self, SoundSampleData* sample)
{
    AxVoiceSrc unused;                          // the original has it too
    AxVoiceNode* node = self->freeNodes.Next(0);
    if (!node) return 0;
    _AXVPB* voice = AXAcquireVoice(1, SoundDriver__AxVoiceLostCallback, node);
    if (!voice) return 0;
    self->freeNodes.Remove(node);
    node->voice = voice;
    SetRatio(gAxVoiceSrc, (float)(U32)sample->format.rate / gSoundOutputRate);
    MIXInitChannel(voice, 1, MixerInput(SoundDriver__GetMasterVolume()), kMixSilence, kMixSilence, kMixPanCenter, kMixSurroundPanFront, 0);
    AXSetVoiceAddr(voice, &sample->addr);
    AXSetVoiceSrcType(voice, 1);
    AXSetVoiceSrc(voice, &gAxVoiceSrc);
    AXSetVoiceAdpcm(voice, &sample->adpcm);
    AXSetVoiceAdpcmLoop(voice, &sample->adpcmLoop);
    AXSetVoiceState(voice, kAxVoiceStop);
    self->usedNodes.AddHead(node);
    return node;
}

extern "C" void SoundDriverGcn__ReleaseAxVoice(SoundDriverGcn* self, AxVoiceNode* node)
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
    if (gSoundDriver) {
        AxStream* stream = gSoundDriver->axStream;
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
        gSoundPanScale = 0.0f;
        break;
    case 1:
    case 3:
    case 4:
        gSoundPanScale = 1.0f;
        break;
    case 2:
        gSoundPanScale = -1.0f;
        break;
    }
}

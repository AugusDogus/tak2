// Small functions of the sound classes: sample flags, default answers of the driver, and the destructors of streams, zones and fade curves.
#define OWNS_8026A334
#include "game/functions.h"
#include "game/collision.h"
#include "game/offset.h"
#include "game/sound.h"

extern "C" {
extern const char fadeCurveVtable[] asm("_vt.9FadeCurve");
extern const char zoneVtable[] asm("_vt.4Zone");
extern const char envSoundSpawnerVtable[] asm("_vt.15EnvSoundSpawner");
extern const char envSoundEmitterZoneVtable[] asm("_vt.15EnvSoundEmitter.4Zone");
extern const char envSoundEmitterVtable[] asm("_vt.15EnvSoundEmitter");

// The voice reclaim policies, to which lbl_803A8BE4 points: objects without members.
extern VoiceReclaimNone lbl_80405FEC;
extern VoiceReclaimFirst lbl_80405FF0;
extern VoiceReclaimRandom lbl_80405FF4;
extern VoiceReclaimQuietest lbl_80405FF8;
extern VoiceReclaimFarthest lbl_80405FFC;
}
inline void* operator new(unsigned, void* at) { return at; }

// Static initialisation of the original file.
extern "C" void VoiceReclaim__ConstructStatics(int construct, int priority)
{
    if (priority == 0xFFFF && construct) {
        new (&lbl_80405FEC) VoiceReclaimNone;
        new (&lbl_80405FF0) VoiceReclaimFirst;
        new (&lbl_80405FF4) VoiceReclaimRandom;
        new (&lbl_80405FF8) VoiceReclaimQuietest;
        new (&lbl_80405FFC) VoiceReclaimFarthest;
    }
}

// Whether a sample format has one of the flags in mask.
extern "C" int SoundFlags__Test(SampleFormat* format, int mask)
{
    if (format->flags & mask) return 1;
    return 0;
}

extern "C" void SoundFlags__Set(SampleFormat* format, int mask, int on)
{
    if (on) format->flags |= mask;
    else format->flags &= ~mask;
}

SoundListener::~SoundListener() {}

int SoundDriver::SoundDriver_v12() { return 0; }
void SoundDriver::BeginEnvironments() {}
void SoundDriver::AddEnvironment(int env) {}
void SoundDriver::EndEnvironments() {}
int SoundDriver::GetMusicTrackCount() { return 0; }
MusicTrackDef* SoundDriver::GetMusicTrackDef(int i) { return 0; }
void SoundDriver::SuspendForMovie() {}
void SoundDriver::ResumeAfterMovie() {}

const char* SoundDriverGcn::GetAxStreamExtension() { return ".dsp"; }
const char* SoundDriverGcn::GetDvdStreamExtension() { return ".adp"; }
const char* SoundDriverGcn::GetBankDirectory() { return "sound\\"; }
const char* SoundDriverGcn::GetStreamDirectory() { return "data_gcn\\stream\\"; }

SoundSample::~SoundSample() {}

Stream::~Stream() {}
int Stream::SetEffectSend(float reverb, float dry) { return 1; }

// GetKind of Sfx2DPlayer and Sfx3DPlayer.
extern "C" int Sfx2DPlayer__GetKind(Sfx2DPlayer* self) { return kSound2D; }
extern "C" int Sfx3DPlayer__GetKind(Sfx3DPlayer* self) { return kSound3D; }

// Some destructors are written out with the vtable that they leave behind: they contain the one of the base class.
extern "C" void EnvZone__Destroy(EnvZone* self, int flags)
{
    OFF(const char*, self, 0x04) = zoneVtable;
    if (flags & 1) operator delete(self);
}

int EnvZone::IsActive() { return 1; }

extern "C" void RandomSoundSpawner__Destroy(RandomSoundSpawner* self, int flags)
{
    OFF(const char*, self, 0x00) = envSoundSpawnerVtable;
    if (flags & 1) operator delete(self);
}

static inline void DestroyZone(Zone& zone) { OFF(const char*, &zone, 0x04) = zoneVtable; }

extern "C" void EnvSoundEmitter__Destroy(EnvSoundEmitter* self, int flags)
{
    OFF(const char*, self, 0x30) = envSoundEmitterZoneVtable;
    OFF(const char*, self, 0x28) = envSoundEmitterVtable;
    DestroyZone(*self);
    EnvSoundSource__Destroy(self, flags);
}

int EnvSoundEmitter::EnvSoundSource_v01() { return 0; }
int EnvSoundEmitter::IsActive() { return enabled; }

int EnvSoundPoint::EnvSoundSource_v01() { return 1; }

FadeCurve::~FadeCurve() {}
void FadeCurve::SetStart(float now) { start = now; }

extern "C" void FadeOutCurve__Destroy(FadeOutCurve* self, int flags)
{
    OFF(const char*, self, 0x08) = fadeCurveVtable;
    if (flags & 1) operator delete(self);
}

extern "C" void FadeInCurve__Destroy(FadeInCurve* self, int flags)
{
    OFF(const char*, self, 0x08) = fadeCurveVtable;
    if (flags & 1) operator delete(self);
}

DialogStreamQueue::~DialogStreamQueue() {}

void SoundOcclusion::End() {}

int DvdStream::GetError() { return error; }
int AxStream::GetError() { return error; }

// Only on or off: each part is sent if its level is above 0.
int AxStream::SetEffectSend(float reverb, float dry)
{
    return SoundDriver__ApplyReverbSend(lbl_80405794, voice, reverb > 0.0f, dry > 0.0f);
}

extern "C" void SineCurve__Destroy(SineCurve* self, int flags)
{
    OFF(const char*, self, 0x08) = fadeCurveVtable;
    if (flags & 1) operator delete(self);
}

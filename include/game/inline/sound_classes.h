#ifndef GAME_INLINE_SOUND_CLASSES_H
#define GAME_INLINE_SOUND_CLASSES_H
// The inline members of the sound classes. The sound unit has the copies of them, in this order.
#include "game/sound.h"
#include "game/functions.h"

inline int SampleFormat::HasDriverChannels() { return HasFlag(kSampleDriverChannels); }
inline void SampleFormat::SetFlag10000(int on) { SetFlag(kSampleFlag10000, on); }
inline void SampleFormat::SetFlag20000(int on) { SetFlag(kSampleFlag20000, on); }
inline void SampleFormat::SetFlag10000000(int on) { SetFlag(kSampleFlag10000000, on); }
// Behind the members that call them, which therefore do not have them inline.
inline int SampleFormat::HasFlag(int mask)
{
    if (flags & mask) return 1;
    return 0;
}
inline void SampleFormat::SetFlag(int mask, int on)
{
    if (on) flags |= mask;
    else flags &= ~mask;
}

inline SoundListener::~SoundListener() {}

inline int SoundDriver::SoundDriver_v12() { return 0; }
inline void SoundDriver::BeginEnvironments() {}
inline void SoundDriver::AddEnvironment(int env) {}
inline void SoundDriver::EndEnvironments() {}
inline int SoundDriver::GetMusicTrackCount() { return 0; }
inline MusicTrackDef* SoundDriver::GetMusicTrackDef(int i) { return 0; }
inline void SoundDriver::SuspendForMovie() {}
inline void SoundDriver::ResumeAfterMovie() {}

#include "game/inline/sound_driver.h"
inline void SoundDriverGcn::SetRatio(AxVoiceSrc& src, float ratio)
{
    U32 fixed = (U32)(ratio * 65536.0f);
    src.ratioHi = fixed >> 16;
    src.ratioLo = fixed;
}

inline SoundSample::~SoundSample() {}

inline Stream::Stream(const char* n)
{
    strncpy(name, n, sizeof(name) - 1);
    name[sizeof(name) - 1] = 0;
}
inline Stream::~Stream() {}
inline int Stream::SetEffectSend(float reverb, float dry) { return 1; }

inline int Sfx2DPlayer::GetKind() { return kSound2D; }
inline int Sfx3DPlayer::GetKind() { return kSound3D; }

inline EnvZone::~EnvZone() {}
inline int EnvZone::IsActive() { return 1; }

inline EnvSoundSpawner::~EnvSoundSpawner() {}
inline RandomSoundSpawner::~RandomSoundSpawner() {}

inline EnvSoundEmitter::~EnvSoundEmitter() {}
inline int EnvSoundEmitter::GetKind() { return 0; }
inline int EnvSoundEmitter::IsActive() { return enabled; }

inline int EnvSoundPoint::GetKind() { return 1; }

inline FadeCurve::FadeCurve() : scale(1.0f), start(0.0f) {}
inline FadeCurve::~FadeCurve() {}
inline void FadeCurve::SetStart(float now) { start = now; }
inline TimedCurve::TimedCurve() : length(1.0f) {}
inline TimedCurve::~TimedCurve() {}
inline FadeOutCurve::FadeOutCurve() {}
inline bool FadeOutCurve::IsDone(float now) { return now - start - length > 0.0f; }
inline FadeOutCurve::~FadeOutCurve() {}
inline FadeInCurve::FadeInCurve() {}
inline bool FadeInCurve::IsDone(float now) { return now - start - length > 0.0f; }
inline FadeInCurve::~FadeInCurve() {}

inline DialogStreamQueue::~DialogStreamQueue() {}

inline void SoundOcclusion::End() {}

inline int DvdStream::GetError() { return error; }

inline int AxStream::GetError() { return error; }
// Only on or off: each part is sent if its level is above 0.
inline int AxStream::SetEffectSend(float reverb, float dry)
{
    return SoundDriverGcn__ApplyReverbSend(gSoundDriver, voice, reverb > 0.0f, dry > 0.0f);
}

inline SineCurve::~SineCurve() {}

#endif

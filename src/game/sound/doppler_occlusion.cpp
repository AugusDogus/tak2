// What the listener hears of a 3D sound: doppler shift, occlusion by the surfaces in between, volume and pan.
#include "game/functions.h"
#include "game/sound.h"
#include "math/geom.h"

// Frequency heard by a moving listener from a source at rest: f * (c + v) / c.
// Speeds of sound or more are ignored, here and below: the frequency stays as it is.
extern "C" float Sound__DopplerMovingListener(Vec3f* source, Vec3f* listener, Vec3f* listenerVel, float frequency, float speedOfSound)
{
    Vec3f toSource = *source - *listener;
    float speed = Dot(Unit(Self(toSource)).Ref(), *listenerVel);
    if (__builtin_fabsf(speed) >= speedOfSound) return frequency;
    return frequency * (speedOfSound + speed) / speedOfSound;
}

// Frequency heard by a listener at rest from a moving source: f * c / (c - v).
extern "C" float Sound__DopplerMovingSource(Vec3f* source, Vec3f* sourceVel, Vec3f* listener, float frequency, float speedOfSound)
{
    Vec3f toListener = *listener - *source;
    float speed = Dot(Unit(Self(toListener)).Ref(), *sourceVel);
    if (__builtin_fabsf(speed) >= speedOfSound) return frequency;
    return frequency * speedOfSound / (speedOfSound - speed);
}

// The linker dropped the function here, only its constants are left. The body is a guess: a sibling of the two
// above and the one below, with the speed at which source and listener move apart.
float Sound__Dropped1(Vec3f* source, Vec3f* listener, Vec3f* relativeVel, float frequency, float speedOfSound)
{
    Vec3f toListener = Unit(*listener - *source);
    float speed = Dot(toListener, *relativeVel);
    return frequency * speedOfSound / (speedOfSound + speed);
}

// Frequency heard when both move, by the speed at which they approach each other: f * (1 + v / c).
extern "C" float Sound__DopplerBothMoving(Vec3f* source, Vec3f* sourceVel, Vec3f* listener, Vec3f* listenerVel, float frequency, float speedOfSound)
{
    Vec3f toListener = Unit(*listener - *source);
    float speed = Dot(toListener, *sourceVel) - Dot(toListener, *listenerVel);
    if (__builtin_fabsf(speed) >= speedOfSound) return frequency;
    return frequency * (speed / speedOfSound + 1.0f);
}

static inline bool IsAtRest(const Vec3f& vel) { return __builtin_fabsf(LenSq(vel)) < 1e-7f; }

// Frequency of a sound after the doppler effect.
extern "C" float Sound__ComputeDopplerFrequency(Vec3f* source, Vec3f* sourceVel, Vec3f* listener, Vec3f* listenerVel, float frequency, float speedOfSound)
{
    bool sourceRests = IsAtRest(*sourceVel);
    bool listenerRests = IsAtRest(*listenerVel);
    if (sourceRests && listenerRests) return frequency;
    if (sourceRests) return Sound__DopplerMovingListener(source, listener, listenerVel, frequency, speedOfSound);
    if (listenerRests) return Sound__DopplerMovingSource(source, sourceVel, listener, frequency, speedOfSound);
    return Sound__DopplerBothMoving(source, sourceVel, listener, listenerVel, frequency, speedOfSound);
}

SoundOcclusion::SoundOcclusion() { SoundOcclusion__ResetSurfaces(this); }

SoundOcclusion::~SoundOcclusion() {}

// Every surface blocks the sound completely until SoundOcclusion__SetSurface sets it.
extern "C" void SoundOcclusion__ResetSurfaces(SoundOcclusion* self)
{
    for (int i = 0; i < 256; i++) {
        self->surfaces[i].volume = 0.0f;
        self->surfaces[i].pitch = 1.0f;
    }
}

extern "C" void SoundOcclusion__SetSurface(SoundOcclusion* self, int surface, SurfaceOcclusion* effect) { self->surfaces[surface] = *effect; }

// Multiplies the effects of all surfaces between the two points. 0 if the sound is no longer audible.
extern "C" int SoundOcclusion__Compute(SoundOcclusion* self, Vec3f* from, Vec3f* to, float* volume, float* pitch)
{
    Vec3f pos;
    unsigned char surface;
    *volume = 1.0f;
    *pitch = 1.0f;
    if (!self->Begin(from, to)) return 1;
    int audible = 1;
    while (audible) {
        if (!self->Next(&pos, &surface)) break;
        SurfaceOcclusion* effect = &self->surfaces[surface];
        *volume *= effect->volume;
        *pitch *= effect->pitch;
        audible = __builtin_fabsf(*volume) >= 1e-7f;
    }
    self->End();
    return audible;
}

// Pan and volume of a sound at a world position, for a listener with this view matrix. Full volume up to innerRadius,
// silent beyond range: the result is then 0.
extern "C" int Sound__ComputePanAndVolume(Mtx44* view, Vec3f* pos, float* pan, float* volume, float panScale, float innerRadius, float range)
{
    Vec3f local = view->TransformOnce(*pos);
    float distance = local.Length();
    int audible = distance <= range;
    if (audible) {
        *volume = Sound__ComputeDistanceAttenuation(distance, innerRadius, range);
        *pan = Sound__ComputePan(&local, panScale);
    } else {
        *volume = 0.0f;
        *pan = 0.0f;
    }
    return audible;
}

// The linker dropped the functions here, only their constants are left. The bodies are guesses: the volume of a sound
// that falls linearly to 0 at range, percent to a byte and back, and the reverse of Sound__VolumeToLog.
float Sound__Dropped2(float distance, float range)
{
    float volume = 1.0f - distance / range;
    if (volume < 0.0f) volume = 0.0f;
    return volume;
}

int Sound__Dropped3(int percent)
{
    float part = (float)percent * 0.01f;
    return (int)(part * 255.0f + 0.5f);
}
int Sound__Dropped4(int byte)
{
    float part = (float)byte * (1.0f / 255.0f);
    return (int)(part * 100.0f);
}

float Sound__Dropped5(float log) { return Clamp(powf(10.0f, Clamp(log, -100.0f, 0.0f) * 0.03f), 0.0f, 1.0f); }

// Volume from 0 to 1 on a logarithmic scale from -100 (silent) to 0 (full).
extern "C" float Sound__VolumeToLog(float volume)
{
    float linear = Clamp(volume, 0.0f, 1.0f);
    if (linear > 0.0f) return Clamp(log10f(powf(linear, 1.0f / 3.0f)) * 100.0f, -100.0f, 0.0f);
    return -100.0f;
}

// The linker dropped the function here, only its constants are left. The body is a guess: the reverse of
// Sound__VolumeToLogHundredths.
float Sound__Dropped6(int hundredths) { return Sound__Dropped5((float)hundredths * 0.01f); }

// The same in hundredths: -10000 to 0.
extern "C" int Sound__VolumeToLogHundredths(float volume) { return (int)(Sound__VolumeToLog(volume) * 100.0f); }

// The linker dropped the functions here, only their constants are left. The bodies are guesses: a pan from -1 to 1
// on a logarithmic scale from -100 to 100, and the reverse from hundredths.
float Sound__Dropped7(float pan)
{
    pan = Clamp(pan, -1.0f, 1.0f);
    if (pan < 0.0f) return -100.0f - Sound__VolumeToLog(-pan);
    return Sound__VolumeToLog(pan) + 100.0f;
}
float Sound__Dropped8(int hundredths)
{
    float log = Clamp((float)hundredths * 0.01f, -100.0f, 100.0f);
    if (log < 0.0f) return -Sound__Dropped5(-100.0f - log);
    return Sound__Dropped5(log - 100.0f);
}

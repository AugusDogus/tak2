// What the listener hears of a 3D sound: doppler shift, occlusion by the surfaces in between, volume and pan.
#define OWNS_8026A334
#include "game/functions.h"
#include "game/offset.h"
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

extern "C" {
extern const char soundOcclusionVtable[] asm("_vt.14SoundOcclusion");
void SoundOcclusion__ResetSurfaces(SoundOcclusion* self);
}

// Constructor of SoundOcclusion.
extern "C" SoundOcclusion* SoundOcclusion__Construct(SoundOcclusion* self)
{
    OFF(const char*, self, 0x800) = soundOcclusionVtable;
    SoundOcclusion__ResetSurfaces(self);
    return self;
}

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
extern "C" int SoundEffectParams__ComputeOcclusion(SoundOcclusion* self, Vec3f* from, Vec3f* to, float* volume, float* pitch)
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

// Volume from 0 to 1 on a logarithmic scale from -100 (silent) to 0 (full).
extern "C" float Sound__VolumeToLog(float volume)
{
    float linear = Clamp(volume, 0.0f, 1.0f);
    if (linear > 0.0f) return Clamp(log10f(powf(linear, 1.0f / 3.0f)) * 100.0f, -100.0f, 0.0f);
    return -100.0f;
}

// The same in hundredths: -10000 to 0.
extern "C" int Sound__VolumeToLogHundredths(float volume) { return (int)(Sound__VolumeToLog(volume) * 100.0f); }

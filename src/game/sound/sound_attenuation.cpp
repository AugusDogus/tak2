// Volume and pan of a sound at a distance from the listener, and the base classes of the sound zones and spawners.
#define OWNS_8026B89C
#include "game/functions.h"
#include "game/collision.h"
#include "game/sound.h"
#include "math/geom.h"

// 1 up to the distance min, falling linearly to 0 at max.
extern "C" float Sound__ComputeDistanceAttenuation(float distance, float min, float max)
{
    if (distance <= min) return 1.0f;
    float volume = 1.0f - (distance - min) / (max - min);
    return Clamp(volume, 0.0f, 1.0f);
}

// Pan from -1 to 1 of a point in listener space: the sine of its horizontal angle times width.
// A point straight above, below or at the listener counts as fully to the side of +x.
extern "C" float Sound__ComputePan(Vec3f* point, float width)
{
    float side;
    if (__builtin_fabsf(point->x) < 1e-7f && __builtin_fabsf(point->z) < 1e-7f) side = 1.0f;
    else {
        float x = point->x;
        side = x / sqrtf(x * x + point->z * point->z);
    }
    return Clamp(side * width, -1.0f, 1.0f);
}

Zone::~Zone() {}

void Zone::DebugDraw() {}

EnvSoundSpawner::~EnvSoundSpawner() {}

// The static initialiser of the original file: sets up the voice reclaim policies.
extern "C" void Sound__StaticInit() { VoiceReclaim__ConstructStatics(1, 0xFFFF); }

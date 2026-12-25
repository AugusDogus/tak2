// Volume and pan of a sound at a distance from the listener, the flags of a sample format, and the constants of the sound code.
#include "game/functions.h"
#include "game/collision.h"
#include "game/sound.h"
#include "math/geom.h"

// Behind the code that calls them, which therefore does not have them inline.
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

// 1 up to the distance min, falling linearly to 0 at max.
extern "C" inline float Sound__ComputeDistanceAttenuation(float distance, float min, float max)
{
    if (distance <= min) return 1.0f;
    float volume = 1.0f - (distance - min) / (max - min);
    return Clamp(volume, 0.0f, 1.0f);
}

// Pan from -1 to 1 of a point in listener space: the sine of its horizontal angle times width.
// A point straight above, below or at the listener counts as fully to the side of +x.
extern "C" inline float Sound__ComputePan(Vec3f* point, float width)
{
    float side;
    if (__builtin_fabsf(point->x) < 1e-7f && __builtin_fabsf(point->z) < 1e-7f) side = 1.0f;
    else {
        float x = point->x;
        side = x / sqrtf(x * x + point->z * point->z);
    }
    return Clamp(side * width, -1.0f, 1.0f);
}

// The code reads these constants from memory, so the original defines them after it. Those that no code uses are named by their
// neighbours.
extern const S32 kSampleFlag1 = 1;
extern const S32 kSampleFlag2 = 2;
extern const S32 kSampleFlag4 = 4;
const S32 kSampleDriverChannels = 0x10;
const S32 kSampleFlag10000 = 0x10000;
const S32 kSampleFlag20000 = 0x20000;
const S32 kSampleFlag10000000 = 0x10000000;
extern const S32 kSampleFlag80000000 = 0x80000000;
const S32 kDefaultSampleFlags = 0x10007;
extern const S32 lbl_804070C0 = 0x80010001;
extern const S32 lbl_804070C4 = 0x30001;
extern const S32 lbl_804070C8 = 60;
extern const S32 lbl_804070CC = 0;

const S32 kMixSilence = -904;
extern const S32 kMixFull = 0;
extern const S32 kMixPanRight = 127;
const S32 kMixPanCenter = 64;
extern const S32 kMixPanLeft = 0;
extern const S32 kMixSurroundPanCenter = 64;
const S32 kMixSurroundPanFront = 127;

extern const S32 kMaxSampleRate = 100000;
extern const S32 kMinSampleRate = 0;
extern const S32 lbl_804070F4 = -1;

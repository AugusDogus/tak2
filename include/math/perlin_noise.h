#ifndef MATH_PERLIN_NOISE_H
#define MATH_PERLIN_NOISE_H
// Perlin noise in one and two dimensions, about -1 to 1, after Ken Perlin's noise.c.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

// Tables of 256 entries that are repeated, plus two, so that an index need not wrap.
struct PerlinNoise {
    S32 perm[514];                      // permutation of 0 to 255
    Vec3f grad3[514];                   // 0x0808, directions for three dimensions, which are not used here
    Vec2f grad2[514];                   // 0x2020, directions
    F32 grad1[514];                     // 0x3030, slopes
    PerlinNoise();
};
SIZE_CHECK(PerlinNoise, 0x3838);

extern "C" {
extern PerlinNoise gPerlinNoise;        // noise of the wave signals
}

#endif

#ifndef GAME_INLINE_NEAR_ZERO_H
#define GAME_INLINE_NEAR_ZERO_H
// The sign of a number with a tolerance. It stands before the function that it calls: so the compiler does not put that one into it.
#include "math/geom.h"

extern "C" int IsNearZero(float v, float tolerance);

static inline float Sign(float v)
{
    if (IsNearZero(v, 1e-07f)) return 0.0f;
    if (v > 0.0f) return 1.0f;
    return -1.0f;
}

#ifdef UNIT_COPIES
// Whether v is within tolerance of 0.
extern "C" inline int IsNearZero(float v, float tolerance) { return Abs(v) < tolerance; }
#endif

#endif

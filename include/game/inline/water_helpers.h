#ifndef GAME_INLINE_WATER_HELPERS_H
#define GAME_INLINE_WATER_HELPERS_H
// Small helpers that several files of the world effects share.
#include "game/functions.h"
#include "game/water.h"
#include "math/perlin_noise.h"

static inline bool IsNegligible(float f) { return __builtin_fabsf(f) < 1e-7f; }

// Segment against a box, by separating axes.
static inline bool Touches(const Segment& s, const Aabb& box)
{
    Vec3f center = (s.a + s.b) * 0.5f;
    Vec3f half = s.b - center.Ref();
    Vec3f absHalf = Abs(half);
    Vec3f boxCenter = (box.hi + box.lo).Ref() * 0.5f;
    Vec3f d = center.Ref() - boxCenter;
    Vec3f boxHalf = box.hi - boxCenter;
    Vec3f absD = Abs(d);
    Vec3f sum = absHalf + boxHalf;
    if (absD.x > sum.x || absD.y > sum.y || absD.z > sum.z) return false;
    Vec3f n = Abs(Cross(d, half));
    if (n.x > boxHalf.y * absHalf.z + boxHalf.z * absHalf.y || n.y > boxHalf.x * absHalf.z + boxHalf.z * absHalf.x) return false;
    return n.z <= boxHalf.x * absHalf.y + boxHalf.y * absHalf.x;
}

static inline Vec3f TriangleNormal(const Vec3f& a, const Vec3f& b, const Vec3f& c)
{
    Vec3f n = Cross(c - b, a - b);
    Self(n).Normalize();
    return n;
}
static inline bool HitPlane(const Segment* s, const Vec3f& a, const Vec3f& n, float* t, Vec3f* p)
{
    Vec3f d = s->b - s->a;
    float k = Dot(d.Ref(), n);
    if (__builtin_fabsf(k) < 1e-7f) return false;
    *t = Dot(a - s->a, n) / k;
    if (*t < 0.0f || *t > 1.0f) return false;
    *p = s->a + d.Ref() * *t;
    return true;
}
// Sign that tells on which side of the edge a -> b a point is, in two dimensions.
static inline int EdgeSide(float bx, float by, float x, float y, float ax, float ay)
{
    float ex = bx - ax, ey = by - ay, dx = x - bx, dy = y - by;
    return Triangle__EdgeSign(ex * dy - ey * dx);
}

// Value of a noise table, the nearest entry or interpolated; t counts periods.
static inline float NearestNoise(NoiseTable& noise, float t)
{
    t = fmodf(t, 1.0f);
    return noise.values[(int)(t * noise.last + 0.5f)];
}
static inline float SmoothNoise(NoiseTable& noise, float t)
{
    t = fmodf(t, 1.0f);
    float x = t * noise.last;
    float lo = floorf(x);
    float hi = floorf(x + 1.0f);
    float a = noise.values[(int)lo];
    float b = noise.values[(int)hi];
    return a + (b - a) * (x - lo);
}
// Value of a signal.
static inline float Evaluate(WaterSignal& s, float time, float phase)
{
    switch (s.type) {
    case kWaterSignal_Sin: return s.amp * sinf(time * s.freq + phase);
    case kWaterSignal_Cos: return s.amp * cosf(time * s.freq + phase);
    case kWaterSignal_Noise:
        return s.amp * PerlinNoise__TileableNoise1(&gPerlinNoise, fmodf(time * s.freq + phase, s.freq), s.freq);
    case kWaterSignal_FastNoise: return s.amp * NearestNoise(s.noise, time + phase);
    case kWaterSignal_FastSmoothNoise: return s.amp * SmoothNoise(s.noise, time + phase);
    }
    return 0.0f;
}

#endif

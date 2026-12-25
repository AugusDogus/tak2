#include "port/types.h"
#include "math/vec.h"
inline Vec3f& Self(Vec3f& v) { return v; }
inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Gain of listener a moving along b and source c: scaled up while the cosine is inside the range.
extern "C" float fn_8026ABB4(Vec3f* a, Vec3f* b, Vec3f* c, float gain, float range)
{
    Vec3f d = *c - *a;
    float dot = Dot(Unit(Self(d)).Ref(), *b);
    if (__builtin_fabsf(dot) >= range) return gain;
    return gain * range / (range - dot);
}

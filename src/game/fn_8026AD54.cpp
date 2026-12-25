#include "port/types.h"
#include "math/vec.h"
inline Vec3f& Self(Vec3f& v) { return v; }
inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Gain of point c seen from a: full while the difference of its direction along b and d is at least range, else scaled down.
extern "C" float fn_8026AD54(Vec3f* a, Vec3f* b, Vec3f* c, Vec3f* d, float gain, float range)
{
    Vec3f n = Unit(*c - *a);
    float diff = Dot(n, *b) - Dot(n, *d);
    if (__builtin_fabsf(diff) >= range) return gain;
    return gain * (diff / range + 1.0f);
}

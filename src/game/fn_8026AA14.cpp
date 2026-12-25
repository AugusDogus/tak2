#include "port/types.h"
#include "math/vec.h"
inline Vec3f& Self(Vec3f& v) { return v; }
inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// Gain of listener a and source b moving along c: scaled down while the cosine is inside the range.
extern "C" float fn_8026AA14(Vec3f* a, Vec3f* b, Vec3f* c, float gain, float range)
{
    Vec3f d = *a - *b;
    float dot = Dot(Unit(Self(d)).Ref(), *c);
    if (__builtin_fabsf(dot) >= range) return gain;
    return gain * (range + dot) / range;
}

#include "port/types.h"
#include "math/vec.h"
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
// Point on the cubic Bezier curve p0..p3 at t (clamped to [0, 1]) by repeated interpolation: *pt = the point, *tan = the unit tangent there.
extern "C" void fn_801C99B4(Vec3f* p0, Vec3f* p1, Vec3f* p2, Vec3f* p3, Vec3f* pt, Vec3f* tan, float t)
{
    if (t < 0.0f) t = 0.0f;
    else if (t > 1.0f) t = 1.0f;
    Vec3f a, b, c, ab, bc, d;
    a = (*p1 - *p0) * t + *p0;
    b = (*p2 - *p1) * t + *p1;
    c = (*p3 - *p2) * t + *p2;
    ab = (b - a) * t + a;
    bc = (c - b) * t + b;
    d = bc - ab;
    if (tan) *tan = Unit(d);
    if (pt) *pt = d * t + ab;
}

#include "port/types.h"
#include "math/vec.h"
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Unit(const Vec3f& a) { Vec3f v = a; float l = Self(v).Length(); Self(v) *= 1.0f / l; return v; }
// Makes the columns of the 3x3 matrix orthonormal again.
extern "C" void fn_8020CDD8(F32* m)
{
    Vec3f x, y, z;
    x = Vec3f(m[0], m[3], m[6]);
    y = Vec3f(m[1], m[4], m[7]);
    NormFast(x);
    z = Unit(Cross(x, y));
    y = Cross(z, x);
    m[0] = x.x; m[3] = Y(x); m[6] = Z(x);
    m[1] = y.x; m[4] = y.y; m[7] = y.z;
    m[2] = z.x; m[5] = z.y; m[8] = z.z;
}

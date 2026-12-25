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
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
// View matrix of a camera at eye that looks at target.
// out a4=16
extern "C" void fn_8020C6D4(const Vec3f* eye, const Vec3f* target, const Vec3f* up, F32* m)
{
    Vec3f x, y, z;
    z = *eye - *target;
    NormFast(z);
    float d = Dot(*up, z);
    y = *up - z * d;
    NormFast(y);
    x = Cross(y, z);
    m[0] = x.x;
    m[4] = Y(x);
    m[8] = Z(x);
    m[1] = y.x;
    m[5] = y.y;
    m[9] = y.z;
    m[2] = z.x;
    m[6] = z.y;
    m[10] = z.z;
    m[12] = -(x.x * eye->x) - Y(x) * eye->y - Z(x) * eye->z;
    m[13] = -(y.x * eye->x) - y.y * eye->y - y.z * eye->z;
    m[14] = -(z.x * eye->x) - z.y * eye->y - z.z * eye->z;
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}

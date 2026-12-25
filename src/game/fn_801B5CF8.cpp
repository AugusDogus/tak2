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
// Matrix times column vector
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Body {
    U8 pad000[0x21c];
    Vec3f center;    // 0x21c
    Mtx33 orient;    // 0x228
    U8 pad24c[0x324 - 0x24c];
    Vec3f force;     // 0x324 (body space)
    Vec3f torque;    // 0x330 (body space)
    U8 pad33c[8];
    S32 active;      // 0x344
};
// Add the world space force f, applied at world point p.
extern "C" void fn_801B5CF8(Body* o, const Vec3f& f, const Vec3f& p)
{
    Vec3f bf = MulCol(o->orient, f);
    o->force += bf;
    o->torque += Cross(MulCol(o->orient, p - o->center), bf);
    o->active = 1;
}

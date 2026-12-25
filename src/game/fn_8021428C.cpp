#include "port/types.h"
#include "math/vec.h"
struct M44;
extern "C" void fn_802141CC(Vec3f* side, Vec3f* up, Vec3f* fwd, Vec3f* pos, M44* out);
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
    return r;
}
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { a = a - b; return a; }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
// View matrix of an eye that looks at a target.
extern "C" void fn_8021428C(Vec3f* eye, Vec3f* at, Vec3f* worldUp, M44* out)
{
    Vec3f side, up, fwd;
    fwd = *eye;
    fwd -= *at;
    fwd.Normalize();
    up = *worldUp;
    up -= fwd * Dot(*worldUp, fwd);
    up.Normalize();
    side = Cross(up, fwd);
    fn_802141CC(&side, &up, &fwd, eye, out);
}

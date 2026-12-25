#include "port/types.h"
#include "math/vec.h"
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
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct M33 {
    F32 m[9];
    void Set(const Vec3f& a, const Vec3f& b, const Vec3f& c) {
        m[0] = a.x; m[1] = a.y; m[2] = a.z;
        m[3] = b.x; m[4] = b.y; m[5] = b.z;
        m[6] = c.x; m[7] = c.y; m[8] = c.z;
    }
};
// Rotation from a forward and an up vector; both are made orthogonal and unit length in place.
extern "C" void fn_80215534(M33* out, Vec3f* fwd, Vec3f* up)
{
    Vec3f side;
    side = Cross(*up, *fwd);
    *up = Cross(*fwd, side);
    NormFast(side);
    NormFast(*up);
    NormFast(*fwd);
    out->Set(side, *up, *fwd);
}

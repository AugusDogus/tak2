#include "port/types.h"
#include "math/vec.h"
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    Self(r).Set(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
    return r;
}
static inline void Normalize(Vec3f& v) { float inv = 1.0f / v.Length(); v *= inv; }
struct Frame {
    Vec3f right; F32 pad0;
    Vec3f up; F32 pad1;
    Vec3f at; F32 pad2;
    void Set(const Vec3f& r, const Vec3f& u, const Vec3f& a)
    {
        right.x = r.x; right.y = r.y; right.z = r.z;
        up.x = u.x; up.y = u.y; up.z = u.z;
        at.x = a.x; at.y = a.y; at.z = a.z;
    }
};
// Orthonormal frame from an up vector and a direction.
extern "C" void fn_802F12E4(const Vec3f* up, const Vec3f* dir, Frame* o)
{
    Vec3f right = Cross(*up, *dir);
    Normalize(right);
    Vec3f at = Cross(right, *up);
    o->Set(right, *up, at);
}

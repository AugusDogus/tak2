#include "port/types.h"
#include "math/vec.h"
struct Shape { F32 radius, amp; Vec3f a; S32 kind; Vec3f b; };                    // 0x24 bytes
static inline void NormFast(Vec3f& v) { float l = v.Length(); v *= 1.0f / l; }
static inline float LenXZ(const Vec3f& d) { return sqrtf(d.x * d.x + d.z * d.z); }
static inline Vec3f Copy(Vec3f& d, const Vec3f& s) { d.Set(s.x, s.y, s.z); return d; }
// Horizontal (xz) distance from the point (x, 0, z) to the nearest point of the segment a .. b (the nearest point is
// found in 3-D, with the query point at height 0).
extern "C" float fn_80305EE4(void*, Shape* seg, float x, float z)
{
    Vec3f p(x, 0.0f, z);
    Vec3f ap, ab, a, b, c;
    Copy(a, seg->a);
    Copy(b, seg->b);
    ab = b - a;
    ap = p - a;
    float len = ab.Length();
    NormFast(ab);
    float t = (ab * ap).Ref().Sum();
    if (t < 0.0f) c = a;
    else if (t > len) c = b;
    else c = a + ab * t;
    return LenXZ(p - c);
}

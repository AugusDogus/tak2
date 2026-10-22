#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037AF8C[];   // 0.0
extern const F32 lbl_8037AF90[];   // 1.0
}
static inline Vec3f Lerp(const Vec3f& a, const Vec3f& b, float t) { return a + (b - a) * t; }
// Split a cubic Bezier (p0..p3) at t (clamped to [0, 1]): *pt = point at t, *tan = normalised tangent there.
extern "C" void fn_801C99B4(Vec3f* p0, Vec3f* p1, Vec3f* p2, Vec3f* p3, Vec3f* pt, Vec3f* tan, float t)
{
    if (t < lbl_8037AF8C[0]) t = lbl_8037AF8C[0];
    else if (t > lbl_8037AF90[0]) t = lbl_8037AF90[0];
    Vec3f q0 = Lerp(*p0, *p1, t);
    Vec3f q1 = Lerp(*p1, *p2, t);
    Vec3f q2 = Lerp(*p2, *p3, t);
    Vec3f r0 = Lerp(q0, q1, t);
    Vec3f r1 = Lerp(q1, q2, t);
    Vec3f d = r1 - r0;
    if (tan) {
        Vec3f g = d;
        float l = g.Length();
        g *= lbl_8037AF90[0] / l;
        *tan = g;
    }
    if (pt) *pt = r0 + d * t;
}

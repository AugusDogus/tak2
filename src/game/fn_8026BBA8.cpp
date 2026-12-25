#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=1
#include "math/vec.h"
struct Metric { U32 pad[4]; S32 is3d; };
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Squared distance of p from the segment a..b, flat unless is3d; out receives the parameter along the segment.
extern "C" float fn_8026BBA8(Metric* o, Vec3f* p, Vec3f* a, Vec3f* b, F32* out)
{
    Vec3f ab = *b - *a;
    Vec3f& seg = ab;
    const float zero = 0.0f;
    Vec3f ap = *p - *a;
    if (!o->is3d) {
        seg.y = zero;
        ap.y = zero;
    }
    float num = Dot(ap, ab);
    float den = LenSq(ab);
    float t;
    if (!(__builtin_fabsf(den) >= 0.0000001f)) t = zero;
    else t = num / den;
    if (!(t >= 0.0f)) {
        if (out) *out = t;
        return LenSq(ap);
    }
    if (!(t <= 1.0f)) {
        Vec3f v = *p - *b;
        if (!o->is3d) SetY(v, 0.0f);
        if (out) *out = t;
        return LenSq(v);
    }
    Vec3f q = ab * t + *a;
    Vec3f d = *p - q;
    if (!o->is3d) d.y = 0.0f;
    if (out) *out = t;
    return LenSq(d);
}

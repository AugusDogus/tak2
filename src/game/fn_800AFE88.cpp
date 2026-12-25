#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane --zerobss
// ppcdiff-run: PPC_FEWVALS=3
#include "math/vec.h"
extern "C" {
extern Vec3f lbl_803BF764;              // the result vector (function-local static of the original, at its own address)
extern S32 lbl_80405B9C;                // its guard
}
struct Segment { char p0[0x90]; Vec3f a, b; };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Closest(const Vec3f& a, const Vec3f& b, const Vec3f& p)
{
    Vec3f d = b - a;
    Vec3f r = a + d.Ref() * (Dot(p - a, d.Ref()) / Dot(d.Ref(), d.Ref()));
    return r;
}
// Projection of p onto the segment of the prop (ends at +0x90 and +0x9c), unclamped. The result lives in a
// static vector (the original's, lbl_803BF764: callers get a guest address).
extern "C" Vec3f* fn_800AFE88(Segment* s, Vec3f* p)
{
    if (!lbl_80405B9C) lbl_80405B9C = 1;
    lbl_803BF764 = Closest(s->a, s->b, *p);
    return &lbl_803BF764;
}

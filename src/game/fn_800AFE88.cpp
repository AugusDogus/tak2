#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane --zerobss
// ppcdiff-run: PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern Vec3f lbl_803BF764;              // the result vector (function-local static of the original, at its own address)
extern S32 lbl_80405B9C;                // its guard
}
// Projection of p onto the segment of the prop (s; ends at +0x90 and +0x9c), unclamped. The result lives in a
// static vector (the original's, lbl_803BF764: callers get a guest address).
extern "C" Vec3f* fn_800AFE88(char* s, Vec3f* p)
{
    if (!lbl_80405B9C) lbl_80405B9C = 1;
    Vec3f& pt = lbl_803BF764;
    const Vec3f& a = F(Vec3f, s, 0x90);
    const Vec3f& b = F(Vec3f, s, 0x9c);
    // vector temporaries as in the original: every product is rounded on its own (no fused multiply-add)
    Vec3f d = b - a;
    Vec3f w = *p - a;
    float t = (w * d).Ref().Sum() / (d * d).Ref().Sum();
    Vec3f o = a + d * t;
    pt = o;
    return &pt;
}

#include "port/types.h"
#include "math/vec.h"
struct Arc { S32 ok, i4, i8; Vec3f from; Vec3f vel; F32 accel, f28, time; Vec3f to; };
extern "C" { extern Vec3f lbl_803D3C88; extern S32 lbl_80405F18; }
// Position on the arc at time t, in a function-local static (lbl_80405F18 is its guard).
extern "C" Vec3f* fn_801B6B30(Arc* s, float t) {
    if (!lbl_80405F18) lbl_80405F18 = 1;
    Vec3f q;
    q = s->from + s->vel * t;
    const Vec3f& p = q;
    float drop = s->accel * t * t * 0.5f;
    lbl_803D3C88.Set(p.x, p.y + drop, p.z);
    return &lbl_803D3C88;
}

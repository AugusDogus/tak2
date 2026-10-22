#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_803819C0[], lbl_803819C4[], lbl_803819C8[]; }
// The signed byte at +0xc as a scaled float clamped to [lo, hi].
extern "C" float fn_8025E560(char* o)
{
    float lo = lbl_803819C4[0];
    float hi = lbl_803819C8[0];
    float v = (float)PORT_F(signed char, o, 0xc) * lbl_803819C0[0];
    if (v < lo) return lo;
    float r = v;
    if (v > hi) r = hi;
    return r;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_803819D8[], lbl_803819DC[], lbl_803819E0[]; }
// The signed byte at +0xd as a scaled float clamped to [lo, hi].
extern "C" float fn_8025E5D0(char* o)
{
    float lo = lbl_803819DC[0];
    float hi = lbl_803819E0[0];
    float v = (float)PORT_F(signed char, o, 0xd) * lbl_803819D8[0];
    if (v < lo) return lo;
    float r = v;
    if (v > hi) r = hi;
    return r;
}

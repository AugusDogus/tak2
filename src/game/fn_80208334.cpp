#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2*pi
extern F32 lbl_8037DC70[];
}
// Tests whether the angle a lies in the (possibly wrapped) range [b, c].
extern "C" int fn_80208334(float a, float b, float c)
{
    if (__builtin_fabsf(b - c) > lbl_80406F68) {
        if (b < lbl_8037DC70[0]) {
            if (a < lbl_8037DC70[0]) c = c - lbl_80406F6C;
            else b = b + lbl_80406F6C;
        } else {
            if (a < lbl_8037DC70[0]) b = b - lbl_80406F6C;
            else c = c + lbl_80406F6C;
        }
    }
    return (a >= b && a <= c) || (a >= c && a <= b);
}

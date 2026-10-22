// ppcdiff-run: PPC_ARGS=f1=-3.0,f2=2.5,f3=-2.5
// ppcdiff-run: PPC_ARGS=f1=3.0,f2=2.5,f3=-2.5
// ppcdiff-run: PPC_ARGS=f1=-3.0,f2=-2.5,f3=2.5
// ppcdiff-run: PPC_ARGS=f1=3.0,f2=-2.5,f3=2.5
// ppcdiff-run: PPC_ARGS=f1=-2.0,f2=-2.5,f3=2.5
// ppcdiff-run: PPC_ARGS=f1=2.0,f2=2.5,f3=-2.5
// ppcdiff-run: PPC_ARGS=f1=-1.0,f2=-2.0,f3=3.0
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=-2.0,f3=3.0
// ppcdiff-run: PPC_ARGS=f1=-1.0,f2=2.0,f3=-3.0
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=2.0,f3=-3.0
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=0.2,f3=0.9
// ppcdiff-run: PPC_ARGS=f1=1.5,f2=0.2,f3=0.9
// ppcdiff-run: PPC_ARGS=f1=0.1,f2=0.2,f3=0.9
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
    if (a < b || !(a <= c)) {
        if (a < c) return 0;
        if (a > b) return 0;
    }
    return 1;
}

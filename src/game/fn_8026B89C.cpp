// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
extern "C" { extern F32 lbl_80382A94[], lbl_80382A98[]; }
extern "C" float fn_8026B89C(float x, float lo, float hi)
{
    if (!(x > lo)) return lbl_80382A94[0];
    float t = (x - lo) / (hi - lo);
    float v = lbl_80382A94[0] - t;
    if (v < lbl_80382A98[0]) return lbl_80382A98[0];
    float r = v;
    if (v > lbl_80382A94[0]) r = lbl_80382A94[0];
    return r;
}

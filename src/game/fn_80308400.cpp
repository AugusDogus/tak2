// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_803085B4(void *, int, int, float);
void fn_8030850C(S32 *, S32 *, F32 *, float, float);

void fn_80308400(void *arg0, void *arg1, float farg0) {
    S32 ix0;
    S32 ix1;
    F32 tmp1;
    S32 iz0;
    S32 iz1;
    F32 tmp2;
    float amp = farg0;
    float fx;
    float fz;
    float one;
    float gx;
    float gz;
    fn_8030850C(&ix0, &ix1, &tmp1, PORT_F(F32, arg1, 0), PORT_F(F32, arg0, 0xA4));
    fn_8030850C(&iz0, &iz1, &tmp2, PORT_F(F32, arg1, 4), PORT_F(F32, arg0, 0xA8));
    fx = tmp1;
    one = 1.0f;
    fz = tmp2;
    gx = one - fx;
    amp = amp * 0.5f;
    gz = one - fz;
    fn_803085B4(arg0, ix0, iz0, (gx + gz) * amp);
    fn_803085B4(arg0, ix1, iz0, (fx + gz) * amp);
    fn_803085B4(arg0, ix0, iz1, (gx + fz) * amp);
    fn_803085B4(arg0, ix1, iz1, (fx + fz) * amp);
}
}

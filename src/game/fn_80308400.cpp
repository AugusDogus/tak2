// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void WaterMesh__SetCellImpulse(void *, int, int, float);
void WaterMesh__SplitGridCoord(S32 *, S32 *, F32 *, float, float);

void WaterMesh__AddImpulseBilinear(void *arg0, void *arg1, float farg0) {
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
    WaterMesh__SplitGridCoord(&ix0, &ix1, &tmp1, PORT_F(F32, arg1, 0), PORT_F(F32, arg0, 0xA4));
    WaterMesh__SplitGridCoord(&iz0, &iz1, &tmp2, PORT_F(F32, arg1, 4), PORT_F(F32, arg0, 0xA8));
    fx = tmp1;
    one = 1.0f;
    fz = tmp2;
    gx = one - fx;
    amp = amp * 0.5f;
    gz = one - fz;
    WaterMesh__SetCellImpulse(arg0, ix0, iz0, (gx + gz) * amp);
    WaterMesh__SetCellImpulse(arg0, ix1, iz0, (fx + gz) * amp);
    WaterMesh__SetCellImpulse(arg0, ix0, iz1, (gx + fz) * amp);
    WaterMesh__SetCellImpulse(arg0, ix1, iz1, (fx + fz) * amp);
}
}

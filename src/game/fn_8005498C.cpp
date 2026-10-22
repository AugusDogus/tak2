#include "port/types.h"
extern "C" {
extern const F32 lbl_8034F4E0[];
extern const F32 lbl_8034F4E4[];
extern const F32 lbl_8034F4E8[];
}

// Step a second-order filter with input v; returns the new output.
extern "C" float fn_8005498C(F32* f, float v) {
    float r = v * lbl_8034F4E8[0] + (f[2] * lbl_8034F4E8[0] + (f[0] * lbl_8034F4E0[0] - f[1] * lbl_8034F4E4[0]));
    f[2] = f[1];
    f[1] = f[0];
    f[0] = r;
    return r;
}

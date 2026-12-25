// ppcdiff-run: PPC_ARGS=f2=0.0
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=0.0
// ppcdiff-run: PPC_ARGS=f1=-1.0,f2=0.0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float fn_8018C24C(float, float);
extern F32 lbl_80406F68;

float fn_80119DF0(float x, float y) {
    float a = -x;
    float r;
    if (y == 0.0f) {
        if (a == 0.0f) {
            r = 0.0f;
        } else if (!(a <= 0.0f)) {
            r = lbl_80406F68 * 0.5f;
        } else {
            r = -lbl_80406F68 * 0.5f;
        }
    } else {
        r = fn_8018C24C(a, y);
    }
    return r;
}
}

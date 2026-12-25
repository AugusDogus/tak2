// ppcdiff-run: PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern float fn_8025E5D0(void *def);

float fn_80267CA8(char *self) {
    float v = *(F32 *)(self + 0x94) + fn_8025E5D0(*(GP(void) *)(self + 4));
    float lo = 0.0f;
    float hi = 1.0f;
    float r;
    if (!(v >= lo)) {
        r = lo;
    } else if (!(v <= hi)) {
        r = hi;
    } else {
        r = v;
    }
    return r;
}
}

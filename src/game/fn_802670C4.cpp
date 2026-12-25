// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float FadeOutCurve__Evaluate(void *arg0, float farg0) {
    float lo = 0.0f;
    float v = farg0 / PORT_F(F32, arg0, 0x10);
    float hi = 1.0f;
    float r;

    if (!(v >= lo)) {
        r = lo;
    } else if (!(v <= hi)) {
        r = hi;
    } else {
        r = v;
    }
    return 1.0f - r;
}
}

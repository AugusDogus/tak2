// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float fn_8025E560(void *def);
}
// The value (+0x90) plus the object's float (+4), clamped to [lo, hi].
extern "C" float fn_80267C38(char *self) {
    float v = *(F32*)(self + 0x90) + fn_8025E560(*(GP(void)*)(self + 4));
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

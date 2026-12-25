// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern float SoundDef__GetMaxDistance(void *def);

float Voice3D__GetMaxDistance(char *self) {
    float v = *(F32 *)(self + 0x94) + SoundDef__GetMaxDistance(*(GP(void) *)(self + 4));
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

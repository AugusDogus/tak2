// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
float SoundDef__GetMinDistance(void *def);
}
// The value (+0x90) plus the object's float (+4), clamped to [lo, hi].
extern "C" float Voice3D__GetMinDistance(char *self) {
    float v = *(F32*)(self + 0x90) + SoundDef__GetMinDistance(*(GP(void)*)(self + 4));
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

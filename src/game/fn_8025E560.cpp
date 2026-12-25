// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
// The signed byte at +0xc as a scaled float clamped to [lo, hi].
extern "C" float SoundDef__GetMinDistance(void *arg0) {
    float scale = 0.01f;
    float v = (float) (double) (signed char) PORT_F(U8, arg0, 0xC) * scale;
    float lo = 0.0f;
    float hi = 1.0f;
    float r;
    if (v < lo) {
        r = lo;
    } else if (!(v <= hi)) {
        r = hi;
    } else {
        r = v;
    }
    return r;
}

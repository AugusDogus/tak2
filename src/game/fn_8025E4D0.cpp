// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
float fn_8020CA60(void);

float SoundDef__RandomPitch(char *arg0) {
    float r = fn_8020CA60();
    int lo = (signed char) arg0[0xA];
    int hi = (signed char) arg0[0xB];
    float flo = (float) lo;

    return (r * (float) (hi - lo) + flo) * 0.25f;
}
}

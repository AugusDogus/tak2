// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
int fn_802605D0(void*, float);
}
extern "C" int Audio__SetMasterMusicVolume(void *arg0, float farg0) {
    float lo = 0.0f;
    float hi = 1.0f;
    float r = lo;
    if (!(farg0 < lo)) {
        if (!(farg0 <= hi)) r = hi;
        else r = farg0;
    }
    fn_802605D0(arg0, r);
}

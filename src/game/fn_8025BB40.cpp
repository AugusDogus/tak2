// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_80262460(float);

int Audio__SetMasterSfxVolume(float vol) {
    float lo = 0.0f;
    float hi = 1.0f;
    float v = lo;
    if (!(vol < lo)) {
        if (!(vol <= hi)) v = hi; else v = vol;
    }
    fn_80262460(v);
    return 1;
}
}

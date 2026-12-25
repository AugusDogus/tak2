// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
unsigned int fn_801BC6C4(void);
extern U32 lbl_803D49B8[15];
extern F32 gSecPerTick;
extern S32 lbl_80405F44;

void Timer__UpdateFrameDelta(void) {
    unsigned int now;
    int idx;
    float delta;

    now = fn_801BC6C4();
    idx = lbl_80405F44;
    delta = (float)(now - lbl_803D49B8[idx]) * 6.666667e-05f;
    gSecPerTick = delta;
    if (!(delta <= 0.1f)) {
        gSecPerTick = 0.1f;
    }
    lbl_803D49B8[idx] = now;
    lbl_80405F44 = idx + 1;
    if (lbl_80405F44 == 15) {
        lbl_80405F44 = 0;
    }
}
}

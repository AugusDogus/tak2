// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
unsigned int fn_801BC6C4(void);
extern U32 lbl_803D49B8[15];
extern F32 lbl_80405654;
extern S32 lbl_80405F44;

void fn_801BC750(void) {
    unsigned int now;
    int idx;
    float delta;

    now = fn_801BC6C4();
    idx = lbl_80405F44;
    delta = (float)(now - lbl_803D49B8[idx]) * 6.666667e-05f;
    lbl_80405654 = delta;
    if (!(delta <= 0.1f)) {
        lbl_80405654 = 0.1f;
    }
    lbl_803D49B8[idx] = now;
    lbl_80405F44 = idx + 1;
    if (lbl_80405F44 == 15) {
        lbl_80405F44 = 0;
    }
}
}

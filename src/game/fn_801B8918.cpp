#include "game/sysglob.h"
extern "C" int fn_801BADEC(int);
extern "C" int fn_801B8918() {
    int r = 1;
    if (lbl_803A6924.heap) r = fn_801BADEC(lbl_803A6924.heap);
    if (lbl_803A6924.heap2 && lbl_803A6924.heap2 != lbl_803A6924.heap) {
        int b = fn_801BADEC(lbl_803A6924.heap2);
        r = (r != 0) & (b != 0);
    }
    return r;
}

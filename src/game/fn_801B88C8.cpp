#include "game/sysglob.h"
extern "C" void fn_801BADE4(int);
extern "C" int fn_801B88C8() {
    if (lbl_803A6924.heap2) fn_801BADE4(lbl_803A6924.heap2);
    if (lbl_803A6924.heap) fn_801BADE4(lbl_803A6924.heap);
    return 1;
}

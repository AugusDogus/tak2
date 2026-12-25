#include "game/sysglob.h"
extern "C" void fn_801BADE4(int);
extern "C" int fn_801B88C8() {
    if (gHeapInfo.heap2) fn_801BADE4(gHeapInfo.heap2);
    if (gHeapInfo.heap) fn_801BADE4(gHeapInfo.heap);
    return 1;
}

#include "game/sysglob.h"
extern "C" int fn_801BADEC(int);
extern "C" int App__HasMemoryHeaps() {
    int r = 1;
    if (gHeapInfo.heap) r = fn_801BADEC(gHeapInfo.heap);
    if (gHeapInfo.heap2 && gHeapInfo.heap2 != gHeapInfo.heap) {
        int b = fn_801BADEC(gHeapInfo.heap2);
        r = (r != 0) & (b != 0);
    }
    return r;
}

#include "game/sysglob.h"
extern "C" int MemHeap__GetLowWaterMark(int, int, int);
extern "C" int fn_801B8A34(int a, int b) {
    return MemHeap__GetLowWaterMark(gHeapInfo.heap, a, b);
}

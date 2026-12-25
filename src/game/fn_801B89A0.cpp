#include "game/sysglob.h"
extern "C" int MemHeap__GetStats(int, int, int, int, int);
extern "C" int fn_801B89A0(int a, int b, int c, int d) {
    return MemHeap__GetStats(gHeapInfo.heap, a, b, c, d);
}

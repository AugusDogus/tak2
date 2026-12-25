#include "port/types.h"
extern "C" int MemHeap__GetLowWaterMark(S32* h, S32* a, S32* b) {
    if (h[9] != 0x7fffffff) {
        if (a) *a = h[9];
        if (b) *b = h[5] - h[9];
    } else {
        if (a) *a = 0;
        if (b) *b = 0;
    }
}

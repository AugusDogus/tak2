// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct HeapEntry {
    S32 f0;
    S32 f4;
    GP(struct HeapEntry) next;
    S32 fC;
    char pad[8];
    S32 f18;
    char pad2[12];
} HeapEntry;
void OSInitMutex(void*);
extern char gHeapMutex[];
extern HeapEntry lbl_803D4900[4];
extern S32 gCurMemPool;
extern GP(HeapEntry) gFreeMemPools;
extern S32 gMemPoolList;
}
extern "C" void MemHeap__InitializeSystem(void)
{
    OSInitMutex(gHeapMutex);
    for (int i = 0; i < 4; i++) {
        lbl_803D4900[i].fC = 0;
        lbl_803D4900[i].f18 = 0;
        lbl_803D4900[i].f0 = 0;
        lbl_803D4900[i].f4 = 0;
        if (i == 3) {
            lbl_803D4900[i].next = 0;
        } else {
            lbl_803D4900[i].next = &lbl_803D4900[i + 1];
        }
    }
    gMemPoolList = 0;
    gFreeMemPools = lbl_803D4900;
    gCurMemPool = 0;
}

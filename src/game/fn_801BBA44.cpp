#include "game/sysglob.h"
extern "C" { extern int gMemPoolList; void* MemHeap__FindRegion(int, void*); int MemFree(void*); }
// operator delete[]: only blocks that belong to a heap are released.
extern "C" void Heap_DeleteArray(void* p) {
    int has = 1;
    if (!gHeapInfo.heap) has = 0;
    if (has) {
        if (MemHeap__FindRegion(gMemPoolList, p)) MemFree(p);
    }
}

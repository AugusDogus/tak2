// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* p);
void MemHeap__InitializeSystem(void);
void* MemPool_Create(void* lo, int size, int c, const char* name, int e, int f, int g);
int MemPool_SetCurrent(void* heap);
void* VMAlloc(void* a, int b);
unsigned int fn_801B9E78(void* heap);
void DebugPrintf(const char* fmt, ...);
extern GP(void) lbl_80406F50;
extern S32 lbl_80406F54;
typedef struct {
    U32 size;
    S32 handles;
    GP(void) arenaLo;
    GP(void) mainHeap;
    S32 f10;
    S32 f14;
    GP(void) virtHeap;
    S32 f1c;
} HeapState;
extern HeapState gHeapInfo;
}
extern "C" int MemInit(void)
{
    int exists = gHeapInfo.mainHeap != 0;
    if (exists)
        return 1;
    gHeapInfo.arenaLo = OSGetArenaLo();
    void* hi = OSGetArenaHi();
    gHeapInfo.size = (char*)hi - (char*)(void*)gHeapInfo.arenaLo;
    OSSetArenaLo(hi);
    MemHeap__InitializeSystem();
    void* heap = MemPool_Create(gHeapInfo.arenaLo, gHeapInfo.size, 0, "MAIN", gHeapInfo.handles, 0, gHeapInfo.f14);
    gHeapInfo.f10 = 1;
    gHeapInfo.mainHeap = heap;
    MemPool_SetCurrent(gHeapInfo.mainHeap);
    void* va = lbl_80406F50;
    int vsize = lbl_80406F54;
    VMAlloc(va, vsize);
    gHeapInfo.virtHeap = MemPool_Create(va, vsize, 0, "VIRTUAL", 0xc00, 1, gHeapInfo.f1c);
    char* lo = (char*)(void*)gHeapInfo.arenaLo;
    unsigned int size = gHeapInfo.size;
    char* end = lo + size - 1;
    int handles = gHeapInfo.handles;
    DebugPrintf("Layers heap: 0x%08x to 0x%08x, %d bytes, %d handles, %d bytes available for malloc\n", lo, end, size, handles, fn_801B9E78(gHeapInfo.mainHeap));
    return 1;
}

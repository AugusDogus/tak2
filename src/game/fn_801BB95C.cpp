#include "port/types.h"
#include "game/sysglob.h"
extern "C" { extern S32 gNewAlign; int MemAlloc(int, int); void* OSGetArenaLo(); void OSSetArenaLo(void*); }
// operator new[]: from the heap when it exists, otherwise bump the OS arena (32-byte aligned).
extern "C" char* Heap_NewArray(unsigned size) {
    char* p;
    int has = 1;
    if (!gHeapInfo.heap) has = 0;
    if (has) {
        p = (char*)MemAlloc(size, gNewAlign);
        gNewAlign = 8;
    } else {
        p = (char*)(((unsigned)OSGetArenaLo() + 0x1f) & ~0x1f);
        size = (size + 0x1f) & ~0x1f;
        OSSetArenaLo(p + size);
    }
    return p;
}

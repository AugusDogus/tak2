// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
void* OSGetArenaLo(void);
void* OSGetArenaHi(void);
void OSSetArenaLo(void* p);
void fn_801B9DB8(void);
void* fn_801B9F00(void* lo, int size, int c, const char* name, int e, int f, int g);
void fn_801BA014(void* heap);
void* fn_80327F9C(void* a, int b);
unsigned int fn_801B9E78(void* heap);
void fn_801B77D8(const char* fmt, ...);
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
extern HeapState lbl_803A6924;
}
extern "C" int fn_801B86DC(void)
{
    int exists = lbl_803A6924.mainHeap != 0;
    if (exists)
        return 1;
    lbl_803A6924.arenaLo = OSGetArenaLo();
    void* hi = OSGetArenaHi();
    lbl_803A6924.size = (char*)hi - (char*)(void*)lbl_803A6924.arenaLo;
    OSSetArenaLo(hi);
    fn_801B9DB8();
    void* heap = fn_801B9F00(lbl_803A6924.arenaLo, lbl_803A6924.size, 0, "MAIN", lbl_803A6924.handles, 0, lbl_803A6924.f14);
    lbl_803A6924.f10 = 1;
    lbl_803A6924.mainHeap = heap;
    fn_801BA014(lbl_803A6924.mainHeap);
    void* va = lbl_80406F50;
    int vsize = lbl_80406F54;
    fn_80327F9C(va, vsize);
    lbl_803A6924.virtHeap = fn_801B9F00(va, vsize, 0, "VIRTUAL", 0xc00, 1, lbl_803A6924.f1c);
    char* lo = (char*)(void*)lbl_803A6924.arenaLo;
    unsigned int size = lbl_803A6924.size;
    char* end = lo + size - 1;
    int handles = lbl_803A6924.handles;
    fn_801B77D8("Layers heap: 0x%08x to 0x%08x, %d bytes, %d handles, %d bytes available for malloc\n", lo, end, size, handles, fn_801B9E78(lbl_803A6924.mainHeap));
    return 1;
}

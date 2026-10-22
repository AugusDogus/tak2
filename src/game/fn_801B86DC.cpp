#include "port/types.h"
#include "game/sysglob.h"
extern "C" {
extern S32 lbl_80406F50, lbl_80406F54;
void* OSGetArenaLo(); void* OSGetArenaHi(); void OSSetArenaLo(void*);
void fn_801B9DB8();
int fn_801B9F00(int, int, int, const char*, int, int, int);
void fn_801BA014(int h);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
void fn_80327F9C(int, int);
int fn_801B9E78(int);
int fn_801B77D8(const char*, ...);
}
extern "C" int fn_801B86DC() {
    int has = 1;
    if (!lbl_803A6924.heap) has = 0;
    if (!has) {
        lbl_803A6924.base = (int)OSGetArenaLo();
        void* hi = OSGetArenaHi();
        lbl_803A6924.size = (int)hi - lbl_803A6924.base;
        OSSetArenaLo(hi);
        fn_801B9DB8();
        int h = fn_801B9F00(lbl_803A6924.base, lbl_803A6924.size, 0, "MAIN", lbl_803A6924.f4, 0, lbl_803A6924.f14);
        lbl_803A6924.heap = h;
        lbl_803A6924.heapOk = 1;
        fn_801BA014(h);
        int a = lbl_80406F50, b = lbl_80406F54;
        fn_80327F9C(a, b);
        lbl_803A6924.heap2 = fn_801B9F00(a, b, 0, "VIRTUAL", 0xc00, 1, lbl_803A6924.f1c);
        int sz = lbl_803A6924.size;
        int base = lbl_803A6924.base;
        int end = base + sz - 1;
        int f4 = lbl_803A6924.f4;
        fn_801B77D8("Layers heap: 0x%08x to 0x%08x, %d bytes, %d handles, %d bytes available for malloc\n", base, end, sz, f4, fn_801B9E78(lbl_803A6924.heap));
    }
    return 1;
}

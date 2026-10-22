#include "port/types.h"
#include "game/sysglob.h"
extern "C" { extern S32 lbl_80405644; int fn_801BA0CC(int, int); void* OSGetArenaLo(); void OSSetArenaLo(void*); }
// operator new[]: from the heap when it exists, otherwise bump the OS arena (32-byte aligned).
extern "C" char* fn_801BB95C(unsigned size) {
    char* p;
    int has = 1;
    if (!lbl_803A6924.heap) has = 0;
    if (has) {
        p = (char*)fn_801BA0CC(size, lbl_80405644);
        lbl_80405644 = 8;
    } else {
        p = (char*)(((unsigned)OSGetArenaLo() + 0x1f) & ~0x1f);
        size = (size + 0x1f) & ~0x1f;
        OSSetArenaLo(p + size);
    }
    return p;
}

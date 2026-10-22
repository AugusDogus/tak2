#include "game/sysglob.h"
extern "C" { extern int lbl_80405F34; void* fn_801BA238(int, void*); void fn_801BAC74(void*); }
// operator delete[]: only blocks that belong to a heap are released.
extern "C" void fn_801BBA44(void* p) {
    int has = 1;
    if (!lbl_803A6924.heap) has = 0;
    if (has) {
        if (fn_801BA238(lbl_80405F34, p)) fn_801BAC74(p);
    }
}

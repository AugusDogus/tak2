#include "game/curnode.h"
extern "C" { extern CurNode* lbl_80405F20; extern char lbl_80405F38[12] __attribute__((section(".sbss"))); void fn_801B7784(void*, void*); }
extern "C" void fn_801BC184(float f) {
    CurNode* c = lbl_80405F20;
    c->f = f;
    c->w = (c->w & 0x3fffffff) | 0x40000000;
    fn_801B7784(lbl_80405F38, c->ctx);
}

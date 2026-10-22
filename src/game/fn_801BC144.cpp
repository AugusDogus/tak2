#include "game/curnode.h"
extern "C" { extern CurNode* lbl_80405F20; extern char lbl_80405F38[12] __attribute__((section(".sbss"))); void fn_801B7784(void*, void*); }
extern "C" void fn_801BC144(int a) {
    CurNode* c = lbl_80405F20;
    c->v = a;
    c->w = (c->w & 0x3fffffff) | 0x80000000;
    fn_801B7784(lbl_80405F38, c->ctx);
}

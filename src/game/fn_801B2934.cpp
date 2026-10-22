#include "port/types.h"
extern "C" { void fn_802C36F4(void*, int); void fn_801BB9E0(void*); extern char lbl_803798E0[]; extern char lbl_80373600[]; }
struct A { GP(void) vp; GP(void) h; };
extern "C" void fn_801B2934(A* p, int flags) {
    p->vp = lbl_803798E0;
    if (p->h) fn_802C36F4(p->h, 3);
    p->vp = lbl_80373600;
    if (flags & 1) fn_801BB9E0(p);
}

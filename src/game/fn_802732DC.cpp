#include "port/types.h"
struct Grp { S32 a; U16 b; S32 c; U16 d; S32 e, f, g, h, i, j; };
struct G { char pad[0x34]; Grp A; S32 flag; Grp B; };
extern "C" G lbl_803D6D58;
extern "C" void fn_802732DC(void) {
    G* g = &lbl_803D6D58;
    if (!g->flag) asm volatile(".long 1");
    g->flag = 0;
    g->A.a = g->B.a;
    g->A.b = g->B.b;
    g->A.c = g->B.c;
    g->A.d = g->B.d;
    g->A.e = g->B.e;
    g->A.f = g->B.f;
    g->A.g = g->B.g;
    g->A.h = g->B.h;
    g->A.i = g->B.i;
    g->A.j = g->B.j;
}

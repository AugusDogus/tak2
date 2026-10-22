#include "port/types.h"
struct Grp { S32 a; U16 b; S32 c; U16 d; S32 e, f, g, h, i, j; };
struct G { char pad[0x34]; Grp A; S32 flag; Grp B; };
extern "C" G lbl_803D6D58;
extern "C" void fn_80273258(void) {
    G* g = &lbl_803D6D58;
    if (g->flag) asm volatile(".long 1");
    g->flag = 1;
    g->B.a = g->A.a;
    g->B.b = g->A.b;
    g->B.c = g->A.c;
    g->B.d = g->A.d;
    g->B.e = g->A.e;
    g->B.f = g->A.f;
    g->B.g = g->A.g;
    g->B.h = g->A.h;
    g->B.i = g->A.i;
    g->B.j = g->A.j;
}

#include "port/types.h"
extern "C" { int fn_802BEF4C(void); void fn_802BF5E4(int a, int b, void* c, int d); void* memset(void*, int, unsigned int); extern const S32 gScreenWidth[]; }
struct B { S32 k; char pad[0xc]; S16 s10, s12; char pad2[0x34]; };
struct G { char pad[8]; U16 s8; S32 c; };
extern "C" G lbl_803DAE68;
extern "C" short fn_802B7B4C(void) {
    G* g = &lbl_803DAE68;
    short r;
    int x = g->s8; int v = (unsigned short)x; if (v == 0) {
        g->s8 = fn_802BEF4C();
        g->c = v;
        B b;
        memset(&b, 0, 0x48);
        int v0 = gScreenWidth[0];
        int v1 = gScreenWidth[1];
        b.s10 = v0;
        b.s12 = v1;
        b.k = 2;
        fn_802BF5E4(g->s8, 0, &b, 1);
        r = g->s8;
    } else r = (short)x;
    return r;
}

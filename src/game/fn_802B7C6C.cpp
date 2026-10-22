#include "port/types.h"
extern "C" { int fn_802BFB58(int h); int fn_802BFBEC(int h); int fn_802BFD14(int h); void fn_80320CB8(int a, int b, int c, int d); void fn_80320D68(int a, int b, int c, int d); void fn_803213DC(int a, int b); void fn_803205B4(void); }
struct G { char pad[6]; U16 h6; char pad2[8]; U32 w10; };
extern "C" G lbl_803DAE68;
extern "C" short fn_802B7C6C(void) {
    G* g = &lbl_803DAE68;
    int k = 4;
    unsigned short h = g->h6;
    unsigned short a = fn_802BFB58(h);
    unsigned short b = fn_802BFBEC(h);
    int p = fn_802BFD14(h);
    if (!p) return 0;
    if ((g->w10 & 0x3f) == 0x12) k = 3;
    fn_80320CB8(0, 0, a, b);
    fn_80320D68(a, b, k, 0);
    fn_803213DC(p, 0);
    fn_803205B4();
    return h;
}

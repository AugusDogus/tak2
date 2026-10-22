#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
extern "C" { int fn_802BFB58(int h); int fn_802BFBEC(int h); int fn_802BFD14(int h); void fn_80320CB8(int a, int b, int c, int d); void fn_80320D68(int a, int b, int c, int d); void fn_803213DC(int a, int b); void fn_803205B4(void); }
struct G { char pad[8]; U16 h8; char pad2[2]; S32 c; };
extern "C" G lbl_803DAE68;
extern "C" short fn_802B7D40(void) {
    G* g = &lbl_803DAE68;
    int r = 0;
    unsigned short h = g->h8;
    if (h) {
        unsigned short a = fn_802BFB58(h);
        unsigned short b = fn_802BFBEC(h);
        int p;
        if ((p = fn_802BFD14(h)) != 0) {
            fn_80320CB8(0, 0, a, b);
            fn_80320D68(a, b, 4, 0);
            fn_803213DC(fn_802BFD14(h), 0);
            fn_803205B4();
            g->c = 1;
            return h;
        }
        g->c = p;
        r = 0;
    }
    return r;
}

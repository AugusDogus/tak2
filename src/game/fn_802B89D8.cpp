// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=2
#include "port/types.h"
struct E { S32 k; S32 b, c, a, e, g, d; };
struct G { char pad[0x4c]; E t[3]; char p2[0xb8 - 0x4c - 3 * 0x1c]; S32 fb8; };
extern "C" { extern G lbl_803DAE68; extern S32 lbl_803DAF20[]; }
extern "C" void fn_802B89D8(int i, int k, int a, int b, int c, int d, int e, int g) {
    if (!k) {
        if (lbl_803DAE68.t[i].k) lbl_803DAE68.fb8 = 1;
        lbl_803DAE68.t[i].k = k;
        return;
    }
    if (!e) {
        e = b;
        g = c;
        d = a;
    }
    if (lbl_803DAE68.t[i].k != k || lbl_803DAE68.t[i].a != a || lbl_803DAE68.t[i].b != b || lbl_803DAE68.t[i].c != c || lbl_803DAE68.t[i].d != d || lbl_803DAE68.t[i].e != e || lbl_803DAE68.t[i].g != g)
        lbl_803DAF20[0] = 1;
    lbl_803DAE68.t[i].k = k;
    lbl_803DAE68.t[i].a = a;
    lbl_803DAE68.t[i].b = b;
    lbl_803DAE68.t[i].c = c;
    lbl_803DAE68.t[i].d = d;
    lbl_803DAE68.t[i].e = e;
    lbl_803DAE68.t[i].g = g;
}

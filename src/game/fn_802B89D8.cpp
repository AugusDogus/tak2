#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=2
struct E { S32 k; S32 b, c, a, e, g, d; };
struct G { char pad[0x4c]; E t[1]; };
extern "C" {
extern char lbl_803DAE68[];
extern S32 lbl_803DAF20;
}
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802B89D8(int idx, int k, int a, int b, int c, int d, int e, int g) {
    if (!k) {
        if (F(int, lbl_803DAE68 + 0x4c, idx * 0x1c)) F(int, lbl_803DAE68, 0xb8) = 1;
        F(int, lbl_803DAE68 + 0x4c, idx * 0x1c) = k;
        return;
    }
    if (!e) {
        e = b;
        g = c;
        d = a;
    }
    int off = idx * 0x1c;
    if (F(int, lbl_803DAE68 + 0x4c, off) != k || F(int, lbl_803DAE68 + 0x58, off) != a ||
        F(int, lbl_803DAE68 + 0x50, off) != b || F(int, lbl_803DAE68 + 0x54, off) != c ||
        F(int, lbl_803DAE68 + 0x64, off) != d || F(int, lbl_803DAE68 + 0x5c, off) != e ||
        F(int, lbl_803DAE68 + 0x60, off) != g)
        lbl_803DAF20 = 1;
    F(int, lbl_803DAE68 + 0x60, off) = g;
    F(int, lbl_803DAE68 + 0x4c, off) = k;
    F(int, lbl_803DAE68 + 0x58, off) = a;
    F(int, lbl_803DAE68 + 0x50, off) = b;
    F(int, lbl_803DAE68 + 0x54, off) = c;
    F(int, lbl_803DAE68 + 0x64, off) = d;
    F(int, lbl_803DAE68 + 0x5c, off) = e;
}

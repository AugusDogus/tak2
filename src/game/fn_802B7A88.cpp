#include "port/types.h"
extern "C" { int fn_802BEF4C(void); void fn_802BF038(int a, int b); void fn_802BF5E4(int a, int b, void* c, int d); void* memset(void*, int, unsigned int); extern const S32 lbl_803A9380[]; }
struct B { S32 k; char pad[0xc]; S16 s10, s12; char pad2[0x34]; };
struct G { char pad[6]; U16 h6; char pad2[8]; U32 w10; };
extern "C" G lbl_803DAE68;
extern "C" short fn_802B7A88(int u, unsigned b) {
    G* g = &lbl_803DAE68;
    if (!(b & 0x3f)) b |= 2;
    
    if ((&lbl_803DAE68)->h6) {
        if ((&lbl_803DAE68)->w10 == b) return (&lbl_803DAE68)->h6;
        fn_802BF038((&lbl_803DAE68)->h6, 0);
    }
    (&lbl_803DAE68)->h6 = fn_802BEF4C();
    (&lbl_803DAE68)->w10 = b;
    B x;
    memset(&x, 0, 0x48);
    int v0 = lbl_803A9380[0];
    int v1 = lbl_803A9380[1];
    x.s10 = v0;
    x.s12 = v1;
    x.k = (&lbl_803DAE68)->w10;
    fn_802BF5E4((&lbl_803DAE68)->h6, 0, &x, 1);
    return (&lbl_803DAE68)->h6;
}

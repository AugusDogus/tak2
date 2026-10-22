#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8028D150=1,fn_802A2830=0x92000000 PPC_ARGS=f1=1.0,f2=0.0
// ppcdiff-run: PPC_RET=fn_8028D150=1,fn_802A2830=0x92000000 PPC_ARGS=f1=0.0,f2=1.0
// ppcdiff-run: PPC_RET=fn_8028D150=1,fn_802A2830=0x92000000 PPC_ARGS=f1=1.0,f2=1.0
// ppcdiff-run: PPC_RET=fn_8028D150=1,fn_802A2830=0x92000000 PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_RET=fn_8028D150=1,fn_802A2830=0
// ppcdiff-run: PPC_RET=fn_8028D150=0 PPC_FEWVALS=2
struct N { GP(void) p0; char pad[4]; U16 h8; char pad2[0x10 - 0xa]; S32 i10, i14; F32 f18, f1c; };
extern "C" {
extern F32 lbl_80384018[];
extern F32 lbl_8038401C[];
int fn_8028D150(int, S32*, S32*);
int fn_8028E860(int, int);
N* fn_802A2830(int, int, float, float, float, float, int, int, int);
}
extern "C" void* fn_802A0F40(int a0, int a, int b, float f1, float f2, float f3) {
    int x;
    int y;
    if (fn_8028D150(a0, &x, &y)) {
        N* n = fn_802A2830(fn_8028E860(x, y), x, f3, lbl_80384018[0], lbl_80384018[0], lbl_80384018[0], 0, 0, 0);
        if (n) {
            n->i10 = a;
            n->i14 = b;
            n->f18 = f1;
            n->f1c = f2;
            if (f1 == lbl_8038401C[0] && f2 == lbl_80384018[0]) n->h8 = n->h8 | 0x20;
            else if (f1 != lbl_80384018[0] || f2 != lbl_8038401C[0]) n->h8 = n->h8 | 0x40;
            return n->p0;
        }
    }
    return 0;
}

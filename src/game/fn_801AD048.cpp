#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0/7,fn_80319968=0 PPC_AFTER=fn_80319104:a3+0=0x2000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0/7,fn_80319968=0xfffffffa PPC_AFTER=fn_80319104:a3+0=0x2000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0/7,fn_80319968=3 PPC_AFTER=fn_80319104:a3+0=0x2000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=5,fn_801AE11C=0 PPC_AFTER=fn_80319104:a3+0=0x1000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0=1 PPC_RETSEQ=fn_80319104=0xffffffff/5,fn_801AE11C=4
// ppcdiff-run: PPC_POKE=a1+0=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_801AE11C=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
struct O { S32 on; char pad[0x50]; S32 a54[6]; S32 a6c[1]; };
extern "C" {
int fn_80319104(int, S32*, S32*);
int fn_801AE11C(O*, int);
int fn_80319968(int, int, int);
int fn_80318FAC(int);
}
extern "C" int fn_801AD048(O* o, int i)
{
    if (!o->on) return 0xc;
    int a;
    int b;
    int r;
    do {
        r = fn_80319104(i, &a, &b);
    } while (r == -1);
    int v = fn_801AE11C(o, r);
    if (!v) {
        if (b == 0x2000) {
            int r2 = fn_80319968(i, o->a54[i], 0);
            if (!r2 || r2 == -6) r2 = fn_80318FAC(i);
            v = fn_801AE11C(o, r2);
        } else {
            o->a6c[i] = 8;
            return 8;
        }
    }
    o->a6c[i] = v;
    return v;
}

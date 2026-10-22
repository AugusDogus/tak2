// ppcdiff-run: PPC_RET=fn_802C15D8=0
// ppcdiff-run: PPC_ARGS=a1=5 PPC_RET=fn_802B874C=1,fn_802B8728=5,fn_802B871C=6,fn_802C15D8=0x81000000 PPC_POKE=0x81000000=0x00010000,0x81000004=0x82000000
// ppcdiff-run: PPC_ARGS=a1=5 PPC_RET=fn_802B874C=1,fn_802B8728=4,fn_802C15D8=0x81000000 PPC_POKE=0x81000000=0x00010000,0x81000004=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct E { U16 h0; char a[2]; GP(char) v4; S32 v8; };
struct R { S32 v0; S32 v8; };
extern "C" {
extern S32 lbl_804058EC;
int fn_802B874C(void);
int fn_802B871C(void);
int fn_802B8728(void);
R* fn_802C15D8(int a, int b);
}
extern "C" int fn_802BFC80(int v)
{
    int h = lbl_804058EC;
    if (fn_802B874C()) {
        fn_802B871C();
        if (v == fn_802B8728()) v = fn_802B871C();
    }
    R* r = fn_802C15D8(h, v);
    // the original does not return early when the lookup fails: the record pointer becomes 0 and the field below is still read
    // (from address 0x8 / 0x0); kept as in the original, see docs/for_port.md
    S32* e = 0;
    if (r) {
        char* base = *(GP(char)*)((char*)r + 4);
        if (base) e = (S32*)(base + (v - *(U16*)r) * 0xa8);
    }
    return e[2];
}

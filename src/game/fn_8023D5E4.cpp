#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801C0398=0,fn_801CB364=0x81000000 PPC_ARGS=a2=0x82000000,a3=1 PPC_POKE=0x81000000=5,0x81000004=6,0x820001b0=5
// ppcdiff-run: PPC_RET=fn_801C0398=0,fn_801CB364=0
// ppcdiff-run: PPC_RET=fn_801C0398=0x81000000 PPC_ARGS=a2=0x82000000,a3=1 PPC_POKE=0x81000000=5,0x81000004=6,0x820001b0=4,0x820001b4=6
// ppcdiff-run: PPC_RET=fn_801C0398=0x81000000 PPC_ARGS=a2=0x82000000,a3=1 PPC_POKE=0x81000000=0,0x81000004=0
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" { S32* fn_801C0398(int id); S32* fn_801CB364(void* g, int id, int a, int b); void fn_801C035C(void* p, int id); extern char lbl_803D53E4[]; }
extern "C" void fn_8023D5E4(int u, char* x, int i, int id) {
    S32* p = fn_801C0398(id);
    if (!p) {
        p = fn_801CB364(lbl_803D53E4, id, 0, 0);
        if (!p) return;
        fn_801C035C(p, id);
    }
    int off = i << 3;
    int a = p[0];
    if (a) { if (a == *(S32*)(x + 0x1a8 + off)) return; }
    int b = p[1];
    if (b) { if (b == *(S32*)(x + 0x1ac + off)) return; }
    char* e = x + off;
    *(S32*)(e + 0x1a8) = p[0];
    *(S32*)(e + 0x1ac) = p[1];
    *(S32*)(x + 0x1c0 + (i << 2)) = 0;
}

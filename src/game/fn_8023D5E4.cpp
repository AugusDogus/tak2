#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801C0398=0,fn_801CB364=0x81000000 PPC_ARGS=a2=0x82000000,a3=1 PPC_POKE=0x81000000=5,0x81000004=6,0x820001b0=5
// ppcdiff-run: PPC_RET=fn_801C0398=0,fn_801CB364=0
// ppcdiff-run: PPC_RET=fn_801C0398=0x81000000 PPC_ARGS=a2=0x82000000,a3=1 PPC_POKE=0x81000000=5,0x81000004=6,0x820001b0=4,0x820001b4=6
// ppcdiff-run: PPC_RET=fn_801C0398=0x81000000 PPC_ARGS=a2=0x82000000,a3=1 PPC_POKE=0x81000000=0,0x81000004=0
// ppcdiff-run: PPC_SEEDSTUB=1
struct Model { S32 a, b; };
struct Obj { char pad[0x1a8]; Model slots[3]; S32 state[3]; };
extern "C" {
Model* fn_801C0398(int id);
Model* fn_801CB364(void* g, int id, int a, int b);
void fn_801C035C(Model* p, int id);
extern char lbl_803D53E4[];
}
extern "C" void fn_8023D5E4(int u, Obj* x, int i, int id) {
    Model* p = fn_801C0398(id);
    if (!p) {
        p = fn_801CB364(lbl_803D53E4, id, 0, 0);
        if (!p) return;
        fn_801C035C(p, id);
    }
    if (p->a && p->a == x->slots[i].a) return;
    if (p->b && p->b == x->slots[i].b) return;
    x->slots[i] = *p;
    x->state[i] = 0;
}

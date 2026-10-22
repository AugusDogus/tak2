#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
struct E { S16 id; char pad[5]; unsigned char flags; char pad2[0x20]; };
struct O { char pad[4]; unsigned char count; char pad1; E e[1]; };
struct G { char pad[4]; U16 s4; };
extern "C" {
extern G lbl_803DAE68;
void* fn_802B7EE4(void);
short fn_802B7F44(void*, int);
}
extern "C" void fn_802B8560(O* o)
{
    E* e = o->e;
    G* g = &lbl_803DAE68;
    for (int i = 0; i < o->count; i++) {
        if (e->flags & 0x10) e->id = g->s4;
        else e->id = fn_802B7F44(fn_802B7EE4(), e->id);
        e++;
    }
}

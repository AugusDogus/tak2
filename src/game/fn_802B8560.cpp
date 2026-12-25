// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct Stage { S16 bind; char pad[5]; U8 flags; char pad2[32]; };
struct MaterialDef { char pad[4]; U8 count; U8 pad5; Stage stages[1]; };
struct Defaults { char pad[4]; U16 texture; char pad2[4]; };
extern Defaults lbl_803DAE68;
void* fn_802B7EE4(void);
unsigned short fn_802B7F44(void*, int);
}
extern "C" void fn_802B8560(MaterialDef* m)
{
    Stage* s = m->stages;
    for (int i = 0; i < m->count; i++, s++) {
        if (s->flags & 0x10)
            s->bind = lbl_803DAE68.texture;
        else
            s->bind = fn_802B7F44(fn_802B7EE4(), s->bind);
    }
}

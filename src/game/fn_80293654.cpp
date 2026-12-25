// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007,0x81000114=0x1234567c PPC_RET=fn_8029370C=0
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007 PPC_RET=fn_8029370C=1
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010008
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct {
    U32 handle;
    U32 flags;
    char pad[0x110 - 8];
} Emitter;
extern GP(Emitter) lbl_803D66E4[];
int fn_8029370C(unsigned int handle);
}
extern "C" int fn_80293654(unsigned int handle)
{
    Emitter* e = &lbl_803D66E4[0][handle >> 16];
    unsigned int id = e->handle;
    if (id != handle) return 0;
    if (fn_8029370C(id) != 0) return 0;
    e->flags &= ~0x40;
    return 1;
}

// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007,0x81000114=0x12345678 PPC_RET=fn_8029370C=0
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010007 PPC_RET=fn_8029370C=1
// ppcdiff-run: PPC_ARGS=a1=0x00010007 PPC_POKE=0x803D66E4=0x81000000,0x81000110=0x00010008
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; U32 fl; char a[0x108]; };
extern "C" { extern GP(Ent) lbl_803D66E4[]; }
extern "C" {
int fn_8029370C(unsigned h);
void fn_802937D8(void* e);
}
extern "C" int fn_802935D0(unsigned h)
{
    int r = 0;
    Ent* e = &lbl_803D66E4[0][h >> 16];
    if (e->id == h) {
        if (!fn_8029370C(e->id)) {
            e->fl = e->fl | 0x40;
            fn_802937D8(e);
            r = 1;
        }
    }
    return r;
}

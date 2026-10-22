// ppcdiff-plain: off the global lists (lbl_803D6D2C, +4 of lbl_803D6D1C) read as random words, so the walks never end; steered below
// ppcdiff-run: PPC_POKE=0x803D6D2C=0x81000000,0x81000000=0x81000100,0x81000018=2,0x81000100=0,0x81000118=0,0x803D6D20=0x82000000,0x82000000=0x82000100,0x82000100=0
// ppcdiff-run: PPC_POKE=0x803D6D2C=0,0x803D6D20=0 PPC_CMPVALS=1
#include "port/types.h"
struct N { GP(N) next; char pad[0x14]; S32 count; };
struct M { GP(M) next; char pad[0x8c]; S32 flag; };
struct G { S32 a; GP(M) head; S32 pad[2]; S32 p10[4]; S32 p20; };
extern "C" {
extern GP(N) lbl_803D6D2C[];
extern char lbl_803D6D20[];
extern G lbl_803D6D1C;
extern S32 lbl_803D6D40[];
void fn_8029E934(N*, int);
void fn_801BBAB8(void*, int);
void fn_801BBACC(void*, int, int, int);
}
extern "C" void fn_8029D394(void)
{
    for (N* p = lbl_803D6D2C[0]; p; p = p->next)
        for (int i = 0; i < p->count; i++) fn_8029E934(p, i);
    fn_801BBAB8(lbl_803D6D20, 0);
    G* g = &lbl_803D6D1C;
    fn_801BBACC(lbl_803D6D20, g->a, g->p20, 0x98);
    fn_801BBAB8(g->p10, 0);
    for (M* m = g->head; m; m = m->next) m->flag = 0;
    lbl_803D6D40[0] = 1;
}

// ppcdiff-plain: off the global lists (lbl_803D6A18, +4 of lbl_803D6A08) and the record count read as random words, so the walks never end; steered below
// ppcdiff-run: PPC_POKE=0x803D6A18=0x81000000,0x81000000=0x81000100,0x81000100=0,0x803D6A0C=0x82000000,0x82000000=0x82000100,0x82000100=0,0x803D6A30=2,0x803D6A2C=0x83000000,0x803D6A48=0x84000000,0x803D6A78=0x85000000
// ppcdiff-run: PPC_POKE=0x803D6A18=0x81000000,0x81000000=0x81000100,0x81000100=0,0x803D6A0C=0x82000000,0x82000000=0x82000100,0x82000100=0,0x803D6A30=2,0x803D6A2C=0x83000000,0x803D6A48=0x84000000,0x803D6A78=0
// ppcdiff-run: PPC_POKE=0x803D6A18=0x81000000,0x81000000=0x81000100,0x81000100=0,0x803D6A0C=0x82000000,0x82000000=0x82000100,0x82000100=0,0x803D6A30=2,0x803D6A2C=0x83000000,0x803D6A48=0x84000000,0x803D6A78=0x84000000
// ppcdiff-run: PPC_POKE=0x803D6A18=0x81000000,0x81000000=0x81000100,0x81000100=0,0x803D6A0C=0x82000000,0x82000000=0x82000100,0x82000100=0,0x803D6A30=2,0x803D6A2C=0x83000000,0x803D6A48=0,0x803D6A30=0
#include "port/types.h"
struct S5 { S32 a, b, c, d, e; };
struct N { GP(N) next; S32 f4; };
struct G {
    S32 a0; GP(N) head4; char pad8[8]; char s10[0x10]; S32 i20; GP(S32) p24; S32 i28; S32 i2c; S32 i30; char pad34[0xc];
    S32 p40; S32 i44; char s48[0x14]; S5 s5c; S32 p70; S5 s74; S32 i88;
};
extern "C" {
extern GP(N) lbl_803D6A18[];
extern char lbl_803D6A0C[];
extern G lbl_803D6A08;
void fn_8029C638(N*);
void fn_801BBAB8(void*, int);
void fn_801BBACC(void*, int, int, int);
void fn_80281F58(void*);
void fn_801BAC74(int);
void fn_8029A754(void);
void* memset(void*, int, unsigned);
}
extern "C" void fn_8029A510(void)
{
    for (N* p = lbl_803D6A18[0]; p; p = p->next) fn_8029C638(p);
    fn_801BBAB8(lbl_803D6A0C, 0);
    G* g = &lbl_803D6A08;
    fn_801BBACC(lbl_803D6A0C, g->a0, g->i20, 0x3a8);
    fn_801BBAB8(g->s10, 0);
    for (N* p = g->head4; p; p = p->next) p->f4 = 0;
    for (int i = 0; i < lbl_803D6A08.i28; i++) fn_80281F58((char*)(S32*)lbl_803D6A08.p24 + i * 0x18);
    G* h = &lbl_803D6A08;
    if (h->p40) {
        if (h->p40 != h->p70) {
            fn_801BAC74(h->p40);
            int p = h->p70;
            if (p) {
                h->s5c = h->s74;
                h->p40 = p;
                fn_8029A754();
            } else {
                h->i44 = p;
                h->p40 = p;
                memset(h->s48, 0, 0x14);
                memset(&h->s5c, 0, 0x14);
            }
        }
    }
    G* k = &lbl_803D6A08;
    k->i88 = 0;
    k->i30 = 1;
    k->i2c = 1;
}

#include "port/types.h"
struct S5 { S32 a, b, c, d, e; };
struct N { GP(N) next; S32 f4; };
struct List { GP(N) head; GP(N) tail; S32 count; };
struct Item { char b[0x18]; };
struct G {
    GP(N) a0; List free; List used; S32 pad1c; S32 i20; GP(Item) p24; S32 i28; S32 i2c; S32 i30; char pad34[0xc];
    S32 p40; S32 i44; S5 s48; S5 s5c; S32 p70; S5 s74; S32 i88;
};
extern "C" {
extern GP(N) lbl_803D6A18[];
extern List lbl_803D6A0C;
extern G lbl_803D6A08;
void fn_8029C638(N*);
void fn_801BBAB8(List*, int);
void SList__LinkArray(List*, N*, int, int);
void fn_80281F58(Item*);
int MemFree(int);
void SceneMgr__LayoutBuckets(void);
void* memset(void*, int, unsigned);
}
extern "C" void fn_8029A510(void)
{
    N* p;
    for (p = lbl_803D6A18[0]; p; p = p->next) fn_8029C638(p);
    fn_801BBAB8(&lbl_803D6A0C, 0);
    G* g = &lbl_803D6A08;
    SList__LinkArray(&lbl_803D6A0C, g->a0, g->i20, 0x3a8);
    fn_801BBAB8(&g->used, 0);
    for (p = g->free.head; p; p = p->next) p->f4 = 0;
    for (int i = 0; i < lbl_803D6A08.i28; i++) fn_80281F58(&lbl_803D6A08.p24[i]);
    G* h = &lbl_803D6A08;
    if (h->p40 && h->p40 != h->p70) {
        MemFree(h->p40);
        if (h->p70) {
            h->p40 = h->p70;
            h->s5c = h->s74;
            SceneMgr__LayoutBuckets();
        } else {
            h->p40 = 0;
            h->i44 = 0;
            memset(&h->s48, 0, 0x14);
            memset(&h->s5c, 0, 0x14);
        }
    }
    G* k = &lbl_803D6A08;
    k->i2c = 1;
    k->i30 = 1;
    k->i88 = 0;
}

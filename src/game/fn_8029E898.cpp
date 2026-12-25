#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[0x90]; S16 idx; U16 gen; S32 v94; char b[0x4]; };
struct Ent2 { char a[4]; S32 v4; char b[0x10]; S32 v18; char c[0x74]; S16 idx; U16 gen; S32 v94; };
struct S { GP(Ent2) tab; char a[0x18]; U16 gen; };
extern "C" {
extern S lbl_803D6D1C;
extern char lbl_803D6D20[];
Ent2* fn_801BBBB8(void* l);
}
extern "C" Ent2* ShadowMgr__AllocEntry(void)
{
    Ent2* e = fn_801BBBB8(lbl_803D6D20);
    if (!e) return 0;
    S* s = &lbl_803D6D1C;
    e->idx = e - s->tab;
    unsigned short n = s->gen++;
    e->gen = n;
    if (*(S32*)&e->idx == 0) {
        n = s->gen++;
        e->gen = n;
    }
    int z = 0;
    e->v4 = z;
    e->v18 = z;
    e->v94 = z;
    return e;
}

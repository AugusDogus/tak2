#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[4]; S32 c4; char b[0x98]; S16 idx; U16 gen; };
struct Ent2 { char a[0x4]; S32 z; char b[0x98]; S16 idx; U16 gen; };
struct S { GP(Ent2) tab; char a[0x18]; U16 gen; };
extern "C" {
extern S lbl_803D6F58;
extern char lbl_803D6F5C[];
Ent2* fn_801BBBB8(void* l);
}
extern "C" Ent2* ReflectionMgr__AllocEntry(void)
{
    Ent2* e = fn_801BBBB8(lbl_803D6F5C);
    if (!e) return 0;
    S* s = &lbl_803D6F58;
    e->idx = e - s->tab;
    unsigned short n = s->gen++;
    e->gen = n;
    if (*(S32*)&e->idx == 0) {
        n = s->gen++;
        e->gen = n;
    }
    e->z = 0;
    return e;
}

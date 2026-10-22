#include "port/types.h"
#include "game/vtab.h"
struct Ent { S16 idx; U16 gen; S32 a; S32 b; S32 c; char d[0xb8]; };
struct Item { char d[16]; };
struct S { char a[0xc]; GP(Ent) tab; char b[0x460]; U16 gen; };
extern "C" {
extern char lbl_803D62C4[];
extern Item lbl_803D6414[];
Ent* fn_801B79A8(void* l);
void fn_801B79F0(void* a, void* b);
}
extern "C" Ent* fn_8028D3C4(int k)
{
    Ent* e = fn_801B79A8(lbl_803D62C4);
    if (!e) return 0;
    fn_801B79F0(&lbl_803D6414[k], e);
    S* s = (S*)((char*)lbl_803D6414 - 0x160);
    e->idx = e - s->tab;
    unsigned short n = s->gen++;
    e->gen = n;
    if (*(S32*)e == 0) {
        n = s->gen++;
        e->gen = n;
    }
    e->c = 0;
    e->a = 0;
    return e;
}

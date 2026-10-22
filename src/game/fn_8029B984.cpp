#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[4]; S16 idx; U16 gen; char b[0x3a0]; };
struct S { GP(Ent) tab; char a[0x18]; U16 gen; };
extern "C" {
extern S lbl_803D6A08;
extern char lbl_803D6A0C[];
Ent* fn_801BBBB8(void* l);
void* memset(void* p, int c, unsigned n);
}
extern "C" Ent* fn_8029B984(void)
{
    Ent* e = fn_801BBBB8(lbl_803D6A0C);
    Ent* r = 0;
    if (e) {
        memset(e, 0, 0x3a8);
        S* s = &lbl_803D6A08;
        e->idx = e - s->tab;
        unsigned short n = s->gen++;
        e->gen = n;
        if (*(S32*)&e->idx == 0) {
            n = s->gen++;
            e->gen = n;
        }
        r = e;
    }
    return r;
}

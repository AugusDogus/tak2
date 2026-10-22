#include "port/types.h"
#include "game/vtab.h"
struct Ent { char d[0x38]; S16 idx; U16 gen; char e[0x20]; };
struct G { char a[4]; GP(Ent) tab; char b[0x24]; U16 gen; };
extern "C" {
extern G lbl_803D6224;
extern char lbl_803D622C[];
Ent* fn_801BBBB8(void* l);
}
extern "C" Ent* fn_8028B264(void)
{
    Ent* e = fn_801BBBB8(lbl_803D622C);
    if (!e) return 0;
    G* g = &lbl_803D6224;
    e->idx = e - g->tab;
    unsigned short n = g->gen++;
    e->gen = n;
    if (*(S32*)&e->idx == 0) {
        n = g->gen++;
        e->gen = n;
    }
    return e;
}

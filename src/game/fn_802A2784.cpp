#include "port/types.h"
struct Ent { U32 id; char a[4]; U16 fl; char b[0x82]; };
struct S { char a[0x18]; GP(Ent) tab; char b[0x88]; S32 a4; };
struct Ref { U16 k; U16 b; };
struct O { char a[8]; U32 fl; char b[8]; S32 v14; char c[0x20]; S32 n; GP(Ref) p3c; };
extern "C" {
extern S lbl_803D7078;
void fn_802A4D0C(unsigned h, int on);
}
extern "C" void fn_802A2784(O* o)
{
    if (o->fl & 0x10) return;
    o->fl |= 0x10;
    o->v14 = lbl_803D7078.a4++;
    for (int i = 0; i < o->n; i++) {
        Ent* e = &lbl_803D7078.tab[o->p3c[i].k];
        if (e->fl & 4) fn_802A4D0C(e->id, 0);
    }
}

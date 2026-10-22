#include "port/types.h"
#include "game/vtab.h"
struct Ent { U32 id; char a[4]; U16 fl; char b[0x7e]; };
struct S { char a[0x18]; GP(Ent) tab; char b[0x88]; S32 a4; };
struct O { char a[8]; U32 fl; char b[8]; S32 v14; char c[0x20]; S32 n; GP(char) p3c; };
extern "C" {
extern S lbl_803D7078;
void fn_802A4D0C(unsigned h, int on);
}
extern "C" void fn_802A2784(O* o)
{
    if (o->fl & 0x10) return;
    o->fl = o->fl | 0x10;
    S* s = &lbl_803D7078;
    int i = 0;
    int a = s->a4;
    o->v14 = a;
    s->a4 = a + 1;
    if (i < o->n) {
        S* q = s;
        int off = 0;
        do {
            unsigned short k = *(U16*)(o->p3c + off);
            Ent* e = (Ent*)((char*)q->tab + k * 0x8c);
            if (e->fl & 4) fn_802A4D0C(e->id, 0);
            i++;
            off += 4;
        } while (i < o->n);
    }
}

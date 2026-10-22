#include "port/types.h"
#include "game/vtab.h"
struct P { char a[0x18]; S32 v18; };
struct O { char a[0xc8]; GP(O) c8; char b[4]; GP(P) p0d0; char c[8]; U32 dc; };
struct S { char a[0x7c]; S32 v7c; };
extern "C" {
extern S lbl_803D6B0C;
void fn_802AD320(O* o);
}
extern "C" void fn_802AD2A8(O* o)
{
    if (o) {
        unsigned f = o->dc & ~0x400000;
        unsigned orig = o->dc;
        o->dc = f;
        if (!(orig & 0x800000)) {
            O* c = o->c8;
            o->dc = f | 0x800000;
            if (c) fn_802AD320(c);
        }
        o->p0d0->v18 = 1;
    }
    S* s = &lbl_803D6B0C;
    s->v7c = s->v7c + 1;
}

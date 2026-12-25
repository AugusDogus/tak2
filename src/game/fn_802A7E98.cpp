#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[8]; U32 v110; };
extern "C" { extern char lbl_80405F88[4]; int Rand__RangeInt(void* g, int a, int b); }
extern "C" int AnimScript__OpRandomInt(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    int v = s->v30[(signed char)k];
    s->v14 = Rand__RangeInt(lbl_80405F88, 0, v - 1);
    return 0;
}

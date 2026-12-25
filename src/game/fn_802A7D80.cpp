#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[8]; U32 v110; };
extern "C" int AnimScript__OpJumpIfGreaterEqual(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    unsigned char k = s->b8;
    s->b8 = k - 1;
    int v = s->v30[(signed char)k];
    Sl* s2 = o->s[i];
    Sl* s3 = o->s[i];
    if (s3->v14 >= 0) {
        Sl* s2 = o->s[i];
        int r = s2 ? s2->p1c->v20 + v : v;
        *pc = r;
    }
    return 0;
}

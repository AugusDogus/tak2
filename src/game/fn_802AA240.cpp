#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; GP(S32) v20; GP(S32) v24; char d[8]; GP(S32) v30; GP(char) v34; GP(S32) v38; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" int AnimScript__OpCallNative(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    S32* p = (S32*)*pc;
    int idx = *p;
    *pc = (int)PORT_ADDR(p + 1);   // guest address of the next script word
    S32* ft = s->v20;
    typedef int (*Fn)(O*, int, int);
    Fn fn = (Fn)ft[idx];
    if (fn) fn(o, i, s->v24[idx]);
    return 0;
}

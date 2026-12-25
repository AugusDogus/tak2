#include "port/types.h"
struct Sl2 { char a[0x38]; S32 v38; };
struct Sl {
    char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4];
    GP(Sl2) p1c; char d[0x10]; GP(S32) v30;
    int Pop() { return v30[b8--]; }
};
struct T { U16 h; U16 h2; S32 w[4]; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[8]; T t[4]; };
extern "C" int fn_802AA66C(O* o, int i, S32* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = *pc + 4;
    int k = s->Pop();
    unsigned lim = s->Pop();
    o->s[i]->v14 = (unsigned)((float)o->t[k].h * 0.1f) >= lim;
    return 0;
}

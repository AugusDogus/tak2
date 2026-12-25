#include "port/types.h"
struct Defs { char a[0x20]; U32 base; char b[0x14]; S32 v38; };
struct Thread {
    char a[8]; S8 n; S8 b9; U16 h0a; U32 vc; S32 v10; S32 v14; S32 v18; GP(Defs) q; char d[0x10]; GP(U32) st; GP(U8) ty;
    unsigned Pop() { return st[n--]; }
};
struct O { char a[0xf0]; GP(Thread) s[4];
unsigned Addr(int i, unsigned off) { Thread* t = s[i]; if (t) return t->q->base + off; return off; }
};
extern "C" int fn_802A6E44(O* o, int i, S32* pc)
{
    Thread* s = o->s[i];
    if (s && s->q->v38) *pc = *pc + 4;
    unsigned v = s->Pop();
unsigned b = *(U32*)o->Addr(i, ((v >> 8) & 0xff) * 4);
Thread* t = o->s[i]; unsigned r; if (t) r = t->q->base + b; else r = b; t->vc = r;
    o->s[i]->v10 = 0;
    o->s[i]->h0a = v;
    return 0;
}

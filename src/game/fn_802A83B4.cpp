#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; S32 v20; char b[0x14]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; S16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x10]; GP(S32) v30; GP(char) v34; };
struct O { char a[0xf0]; GP(Sl) s[4]; char b[4]; U32 v104; char c[0x1c]; U32 v124; };
extern "C" int AnimScript__OpSwitch(O* o, int i, GP(S32)* pc)
{
    Sl* s = o->s[i];
    if (s) if (s->p1c->v38) *pc = (S32*)((char*)*pc + 4);
    S32* p = *pc;
    int n = p[0];
    *pc = p + 1;
    int idx = n - 1;
    int v = s->v14;
    if (v >= 0) if (v < n) idx = v;
    Sl* t = o->s[i];
    int val = (*pc)[idx];
    int r = t ? t->p1c->v20 + val : val;
    *pc = (S32*)r;
    return 0;
}

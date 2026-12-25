#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x20]; GP(S32) v20; };
struct Sl { char a[0xc]; S32 vc; S32 v10; char b[8]; GP(Sl2) p1c; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" void AnimScript__SetLabelAddress(O* o, int i, int j)
{
    int base = o->s[i] ? (int)o->s[i]->p1c->v20 : 0;
    S32* tab = o->s[i] ? o->s[i]->p1c->v20 : 0;
    o->s[i]->vc = base + tab[j];
    o->s[i]->v10 = 0;
}

// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct Sl2 { char a[0x14]; U32 cnt; char b[8]; S32 v20; char b2[4]; GP(char) tab; char c[0xc]; S32 v38; };
struct Sl { char a[8]; S8 b8; S8 b9; U16 h0a; S32 vc; S32 v10; S32 v14; char c[4]; GP(Sl2) p1c; char d[0x8]; GP(S32) v28; GP(S32) v2c; GP(S32) v30; GP(char) v34; GP(S32) v38; };
struct O { char a[0xf0]; GP(Sl) s[4]; };
extern "C" void fn_802AB5E4(O* o, int i, int v, int a, int b)
{
    Sl* s = o->s[i];
    int fl;
    if (a) fl = 4;
    else if (b) fl = 5;
    else fl = 3;
    s->b8 = s->b8 + 1;
    s->v34[s->b8] = fl;
    s->v30[s->b8] = v;
}

// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
struct Defs { char a[0x38]; S32 v38; };
// A script thread: its value stack holds 4-byte cells, float or int, with one type byte per cell.
struct Thread {
    char a[8]; S8 n; S8 b9; S8 ba; U8 nargs; S32 vc; S32 v10; S32 v14; char c[4]; GP(Defs) q; char d[0x10]; GP(F32) st; GP(U8) ty;
    void PushType(int t) { n++; ty[n] = t; }
};
struct O { char a[0xf0]; GP(Thread) s[4]; };
extern "C" void fn_802AB5E4(O* o, int i, int v, int a, int b)
{
    Thread* s = o->s[i];
    if (a) s->PushType(4);
    else if (b) s->PushType(5);
    else s->PushType(3);
    s->st[s->n] = *(float*)&v;
}

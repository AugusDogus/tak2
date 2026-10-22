#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[4]; U16 h4; U16 h6; U16 h8; U16 ha; U16 hc; U16 he; U16 h10; U16 h12; S32 v14; };
struct S { char a[0xa0]; GP(Ent) t[3]; S32 n[3]; };
extern "C" { extern S lbl_803DAE68; int fn_802C0368(int a, int b); }
extern "C" int fn_802B8B64(int i, unsigned k, int v)
{
    unsigned idx = k & 0x7fff;
    char* p = (char*)(idx * 0x18);
    p += (int)lbl_803DAE68.t[i];
    Ent* e = (Ent*)p;
    return fn_802C0368(e->h4, v);
}

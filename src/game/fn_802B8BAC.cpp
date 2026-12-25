#include "port/types.h"
#include "game/vtab.h"
struct Ent { char a[4]; U16 h4; U16 h6; U16 h8; U16 ha; U16 hc; U16 he; U16 h10; U16 h12; S32 v14; };
struct S { char a[0xa0]; GP(Ent) t[3]; S32 n[3]; };
extern "C" { extern S lbl_803DAE68; }
extern "C" void TextureMgr__GetRenderTargetBinds(int i, unsigned k, U16* a, U16* b, U16* c, U16* d)
{
    unsigned idx = k & 0x7fff;
    Ent* e = (Ent*)((char*)lbl_803DAE68.t[i] + idx * 0x18);
    if (a) *a = e->h4;
    if (b) *b = e->h6;
    if (c) *c = e->h8;
    if (d) *d = e->ha;
}

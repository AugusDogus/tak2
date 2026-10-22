// ppcdiff-run: PPC_ARGS=a2=0x0ccccccc
// ppcdiff-run: PPC_ARGS=a2=0x10000000
// ppcdiff-run: PPC_ARGS=a2=100
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "game/vtab.h"
struct O { char a[2]; S16 h2; char b[4]; U32 fl; };
extern "C" { extern F32 lbl_80384410[]; }
extern "C" void fn_802B02D0(O* o, unsigned v)
{
    unsigned r = (unsigned)((float)v * lbl_80384410[0]);
    if (r > 0x7fff) r = 0x7fff;
    o->h2 = r;
    o->fl = o->fl | 2;
}

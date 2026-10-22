#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x398]; F32 f398; };
struct L { char a[4]; GP(N) head; };
extern "C" {
extern F32 lbl_80389B94[];
N* fn_802DCAB0(L* l, int k);
}
extern "C" float fn_802DD1A8(L* l, int k)
{
    N* n = fn_802DCAB0(l, k);
    float r;
    if (!n) r = lbl_80389B94[0];
    else r = n->f398;
    return r;
}

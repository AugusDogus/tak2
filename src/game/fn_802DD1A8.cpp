#include "port/types.h"
#include "game/vtab.h"
struct N { char a[0x398]; F32 f398; };
struct L { char a[4]; GP(N) head; };
extern "C" {
extern F32 lbl_80389B94[];
N* Water__FindPoolByNumber(L* l, int k);
}
extern "C" float fn_802DD1A8(L* l, int k)
{
    N* n = Water__FindPoolByNumber(l, k);
    float r;
    if (!n) r = lbl_80389B94[0];
    else r = n->f398;
    return r;
}

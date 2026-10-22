#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x1d0]; S32 v1d0; };
extern "C" void fn_802D8B3C(O* o, int n)
{
    if (!(n > 0)) n = 1;
    if (n > 8) n = 8;
    o->v1d0 = n;
}

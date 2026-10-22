#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x7c]; S32 v7c; S32 v80; S32 v84; };
extern "C" void fn_802B7088(O* o, int a, int b)
{
    o->v80 = a;
    o->v84 = b;
    o->v7c = 0;
}

#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x11d]; S8 b11d; S8 b11e; };
extern "C" void fn_802D3EC4(O* o, int a, int b)
{
    o->b11d = a;
    o->b11e = b;
}

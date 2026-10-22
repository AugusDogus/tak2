#include "port/types.h"
#include "game/vtab.h"
struct Q { char a[0x20]; U8 b20; };
struct O { char a[0x94]; GP(Q) q; };
extern "C" void fn_802B1644(void* unused, O* o)
{
    o->q->b20 = 0;
}

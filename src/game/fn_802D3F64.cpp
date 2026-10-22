#include "port/types.h"
struct Big { char d[0xb44]; virtual ~Big(); };
struct Owner { char pad[0x164]; GP(Big) big; };
extern "C" void fn_802D3F64(Owner* o)
{
    if (o->big) delete o->big;
    o->big = 0;
}

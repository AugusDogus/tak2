#include "port/types.h"
struct Big { char d[0xb44]; virtual ~Big(); };
struct Owner { char pad[0x164]; GP(Big) big; };
extern "C" void Sphere__DestroyAnimSet(Owner* o)
{
    if (o->big) delete o->big;
    o->big = 0;
}

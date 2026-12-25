#include "port/types.h"
struct O { char pad[0xc]; GP(O) up; };
extern "C" int EzNode__GetIndex(O* o)
{
    int r = 0;
    if (o->up) do {
        o = o->up;
        r++;
    } while (o->up);
    return r;
}

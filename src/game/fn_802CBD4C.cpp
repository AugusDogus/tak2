#include "port/types.h"
#include "game/vtab.h"
struct Pr { S32 a, b; };
extern "C" void* fn_802C9894(void* o, int u, int x, Pr p);
extern "C" void* fn_802CBD4C(void* o, int u, int x, Pr* p)
{
    return fn_802C9894(o, u, x, *p);
}

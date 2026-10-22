#include "port/types.h"
#include "game/vtab.h"
struct Pr { S32 a, b; };
extern "C" void* fn_802C9910(void* o, int u, int x, Pr p, int c);
extern "C" void* fn_802CBD80(void* o, int u, int x, Pr* p, int c)
{
    return fn_802C9910(o, u, x, *p, c);
}

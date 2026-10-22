#include "port/types.h"
#include "game/vtab.h"
struct N { char d[0x10]; VS2(a) virtual ~N(); };
struct O { char a[0x4d8]; GP(N) v4d8; GP(N) v4dc; };
extern "C" void fn_802D6110(O* o)
{
    while (o->v4dc) delete o->v4dc;
    while (o->v4d8) delete o->v4d8;
}

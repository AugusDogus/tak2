#include "port/types.h"
#include "game/vtab.h"
struct N { char d[0x10]; VS2(a) virtual ~N(); };
struct O { char a[4]; GP(N) v4; };
extern "C" void BaseMenu__DestroyChildren(O* o)
{
    while (o->v4) delete o->v4;
}

#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x6a58]; GP(void) v6a58; };
extern "C" void fn_802C7814(void* f, int a);
extern "C" void fn_802CCE28(O* o)
{
    if (o->v6a58) fn_802C7814(o->v6a58, 0x80000002);
}

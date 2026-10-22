#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x6a54]; S32 v6a54; GP(void) v6a58; };
extern "C" void fn_802C7814(void* f, int a);
extern "C" void fn_802CCDF4(O* o)
{
    if (o->v6a58) fn_802C7814(o->v6a58, o->v6a54);
}

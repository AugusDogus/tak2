#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x450]; S32 v450; S32 v454; };
extern "C" void fn_80274C38(int a, int b);
extern "C" int fn_802CA5FC(O* o)
{
    if (o->v450 == o->v454) o->v450 = 0;
    if (o->v454) fn_80274C38(o->v454, 0);
    o->v454 = 0;
    return 0;
}

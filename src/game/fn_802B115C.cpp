#include "port/types.h"
#include "game/vtab.h"
struct O { char a[8]; S32 v8; };
extern "C" int fn_802B115C(O* o)
{
    if (o) return o->v8 == 0;
    return 1;
}

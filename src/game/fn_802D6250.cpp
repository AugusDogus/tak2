#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x15e8]; S32 v15e8; S32 v15ec; };
extern "C" int fn_802D6250(O* o)
{
    int v = o->v15e8;
    if (v) o->v15ec = v;
    return o->v15ec;
}

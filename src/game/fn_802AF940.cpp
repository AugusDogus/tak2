#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xdc]; U32 a10 : 10; U32 f : 1; U32 r : 21; };
extern "C" int fn_802AF940(O* o, int v)
{
    if (o) {
        o->f = v;
        return 1;
    }
    return 0;
}

#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x120]; F32 f120; };
extern "C" int fn_802E83FC(int u, O* o, float f)
{
    if (!o) return 0;
    o->f120 = f;
    return 1;
}

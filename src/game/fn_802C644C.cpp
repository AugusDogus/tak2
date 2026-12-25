#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x58]; S32 v58; S32 v5c; char b[0x1c]; S32 v7c; S32 v80; S32 v84; };
extern "C" int DebugWindow__GetCellAddress(O* o, int x, int y)
{
    if (o->v84) {
        x = x - o->v58;
        y = y - o->v5c;
    }
    return o->v7c + (x << 1) + y * o->v80;
}

#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x18]; S32 w; };
extern "C" int fn_802C55E4(O* o, int x, int y)
{
    return y * o->w + x;
}

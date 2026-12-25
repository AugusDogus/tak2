#include "port/types.h"
#include "game/vtab.h"
struct Col { U32 v; };
struct E { S32 v0; char a[4]; U16 fl; };
extern "C" E* fn_802A2830(void*, int, float, int, Col*, float, float, int, float);
extern "C" int fn_802A0DD4(int a, Col* b, int c, float x, float y, float z)
{
    E* e = fn_802A2830(0, -1, 1.0f, a, b, x, y, c, z);
    if (!e) return 0;
    e->fl |= 0x403;
    return e->v0;
}

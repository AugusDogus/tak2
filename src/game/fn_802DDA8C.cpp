#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0x18]; U8 b18; char c[0x1f]; U8 b38; char d[0x1f]; S32 v58; S32 v5c; };
extern "C" int WaterSurface__GetMeshKind(int unused, O* o)
{
    if (o->v58 <= 1 || o->v5c <= 1) return 0;
    if (o->b18) {
        int r = 2;
        if (o->b38) return r;
    }
    return 1;
}

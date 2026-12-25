#include "port/types.h"
#include "game/vtab.h"
struct G { char a[0x20]; };
extern "C" { void SpatialGrid__GetClampedCell(G* g, float x, float y, S32* ox, S32* oy); }
extern "C" void SpatialGrid__GetCellRange(G* g, F32* p, S32* a, S32* b, S32* c, S32* d)
{
    SpatialGrid__GetClampedCell(g, p[0], p[1], a, b);
    SpatialGrid__GetClampedCell(g, p[2], p[3], c, d);
}

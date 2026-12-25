#include "port/types.h"
#include "game/vtab.h"
struct G { F32 x; F32 y; char a[0xc]; F32 sc; S32 w; S32 h; };
extern "C" void SpatialGrid__GetClampedCell(G* g, float x, float y, S32* ox, S32* oy)
{
    float u = (x - g->x) * g->sc;
    float v = (y - g->y);
    int a = (int)u;
    *ox = a;
    if (a < 0) *ox = 0;
    else if (a >= g->w) *ox = g->w - 1;
    int b = (int)(v * g->sc);
    *oy = b;
    if (b < 0) *oy = 0;
    else if (b >= g->h) *oy = g->h - 1;
}

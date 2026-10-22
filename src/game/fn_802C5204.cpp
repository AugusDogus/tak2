#include "port/types.h"
#include "game/vtab.h"
struct G { F32 x; F32 y; char a[0xc]; F32 sc; S32 w; S32 h; };
extern "C" int fn_802C5204(G* g, F32* p, S32* ox, S32* oy)
{
    float u = p[0] - g->x;
    float v = p[2] - g->y;
    u = u * g->sc;
    int a = (int)u;
    *ox = a;
    if (a < 0) return 0;
    if (a >= g->w) return 0;
    int b = (int)(v * g->sc);
    *oy = b;
    if (b < 0) return 0;
    if (b >= g->h) return 0;
    return 1;
}

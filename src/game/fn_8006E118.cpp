#include "port/types.h"
struct Game { char pad[0x1bc0]; F32 vx; F32 vy; F32 x; F32 y; F32 t; };
// Start moving the cursor from (x0, y0) to (x1, y1) over time t.
extern "C" void fn_8006E118(Game* g, float x0, float y0, float x1, float y1, float t)
{
    g->vy = (y1 - y0) / t;
    g->x = x0;
    g->t = t;
    g->vx = (x1 - x0) / t;
    g->y = y0;
}

#include "port/types.h"
extern "C" void fn_8006E0C8(void*);
struct Game { char pad[0x1bc0]; F32 vx; F32 vy; F32 x; F32 y; F32 t; };
// Advance the cursor move by dt (clamped to the time left) and refresh it (owns its literal).
extern "C" void fn_8006E140(Game* g, float dt)
{
    if (g->t > 0.0f) {
        if (!(g->t >= dt)) dt = g->t;
        g->t = g->t - dt;
        g->x = g->vx * dt + g->x;
        g->y = g->vy * dt + g->y;
        fn_8006E0C8(g);
    }
}

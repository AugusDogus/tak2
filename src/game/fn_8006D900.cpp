#include "port/types.h"
struct Game { char pad[0x3904]; U32 flags; F32 x; F32 y; };
// Set mode bits (a: bit 0, b: bit 3) and the two values; nothing when neither is set.
extern "C" void fn_8006D900(Game* g, float x, float y, int a, int b)
{
    if (!a && !b) return;
    if (a) g->flags = (g->flags & ~6) | 1;
    if (b) g->flags = (g->flags & ~0x30) | 8;
    g->x = x;
    g->y = y;
}

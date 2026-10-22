#include "port/types.h"
extern "C" {
void fn_802F8DF4(int);
void fn_802F8990(float, float, float, float, int);
}
struct Game { char pad[0x1bc8]; F32 x; F32 y; char pad1bd0[0x1bd4 - 0x1bd0]; S32 a; S32 b; };
// Refresh the cursor overlay at (x, y) (owns its literals).
extern "C" void fn_8006E0C8(Game* g)
{
    fn_802F8DF4(g->a);
    int b = g->b;
    float y = g->y;
    float x = g->x;
    fn_802F8990(0.46f, 0.5f, y, x, b);
}

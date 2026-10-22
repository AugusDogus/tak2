#include "port/types.h"
#include "game/vtab.h"
struct G { char a[0x20]; };
extern "C" { void fn_802C528C(G* g, float x, float y, S32* ox, S32* oy); }
extern "C" void fn_802C539C(G* g, F32* p, S32* a, S32* b, S32* c, S32* d)
{
    fn_802C528C(g, p[0], p[1], a, b);
    fn_802C528C(g, p[2], p[3], c, d);
}

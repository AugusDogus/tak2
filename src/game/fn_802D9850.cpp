#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; S32 pad; VS8(a) VS8(b) VS8(c) VS5(d) virtual void s29(); virtual void s30(); };
extern "C" void DebugTextPager__AdjustThunk248(O* o)
{
    o->v0 = 0;
    o->s30();
}

#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x198]; VS8(a) VS7(b) virtual void F(float, float); };
extern "C" void fn_802D2690(V*);
// Refresh, then pass (a + b, c) of the three counters to the virtual at slot 15.
extern "C" void fn_8017D588(V* p)
{
    fn_802D2690(p);
    p->F((float)PORT_F(S32, p, 0x6fc8) + (float)PORT_F(S32, p, 0x7164), (float)PORT_F(S32, p, 0x6fcc));
}

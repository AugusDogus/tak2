#include "port/types.h"
#include "math/vec.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct Block { char pad[0x64]; Vec3f vel; };
struct Owner { char pad[0xc8]; GP(Block) block; };
// Adds a channel vector (z first) to the owner's block vector (+0x64).
extern "C" void Floater__AddVel(Owner* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    o->block->vel += v;
}

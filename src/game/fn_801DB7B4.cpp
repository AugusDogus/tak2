#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_802AB6B8(void* o, int ch);
struct Block { char pad[0x64]; Vec3f vel; };
struct Owner { char pad[0xc8]; GP(Block) block; };
// Adds a channel vector (z first) to the owner's block vector (+0x64).
extern "C" void fn_801DB7B4(Owner* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    o->block->vel += v;
}

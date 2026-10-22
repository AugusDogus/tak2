#include "port/types.h"
#include "math/vec.h"
extern "C" float fn_802AB6B8(void* o, int ch);
// Sets the owner's block vector (+0x64) to a channel vector (z first) rotated by the 3x3 matrix at +0x40.
extern "C" void fn_801DB870(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    Vec3f r = v * PORT_F(Mtx33, g, 0x40);
    v = r;
    PORT_F(Vec3f, g, 0x64) = v;
}

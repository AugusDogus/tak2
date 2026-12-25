#include "port/types.h"
#include "math/vec.h"
extern "C" float ts_PopFloat(void* o, int ch);
// Sets the owner's block vector (+0x64) to a channel vector (z first) rotated by the 3x3 matrix at +0x40.
extern "C" void Floater__SetRelativeVel(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    Vec3f r = v * PORT_F(Mtx33, g, 0x40);
    v = r;
    PORT_F(Vec3f, g, 0x64) = v;
}

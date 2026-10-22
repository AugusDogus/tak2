#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_802AB5A4(void* o, int ch, float v);
extern "C" float fn_802AB6B8(void* o, int ch);
// Pushes the distance between the owner's position (+0x34) and the point (x from the channel, own y, z from the channel).
extern "C" void fn_801DA344(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    Vec3f* me = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    pv->y = me->y;
    Vec3f d = *me - v;
    fn_802AB5A4(o, ch, d.Length());
}

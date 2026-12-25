#include "port/types.h"
#include "math/vec.h"
extern "C" void ts_PushFloat(void* o, int ch, float v);
extern "C" float ts_PopFloat(void* o, int ch);
// Pushes the distance between the owner's position (+0x34) and the point (x from the channel, own y, z from the channel).
extern "C" void Simple__GetXZDistanceToTarget(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    Vec3f* me = (Vec3f*)(PORT_F(char*, o, 0xc8) + 0x34);
    pv->y = me->y;
    Vec3f d = *me - v;
    ts_PushFloat(o, ch, d.Length());
}

#include "port/types.h"
#include "math/vec.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes (z, y, x) of the channel vector rotated by the entry's matrix (+0x40) and moved by its position (+0x34).
extern "C" void Actor__GetWorldPosFromLocalPos(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    char* e = ts_PopActor(o, ch, 0);
    v.x = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    Vec3f w = v * PORT_F(Mtx33, e, 0x40) + PORT_F(Vec3f, e, 0x34);
    ts_PushFloat(o, ch, w.z);
    ts_PushFloat(o, ch, w.y);
    ts_PushFloat(o, ch, w.x);
}

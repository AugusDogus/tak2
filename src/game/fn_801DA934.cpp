#include "port/types.h"
#include "math/vec.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the three floats of the entry's vector (+0x2c4).
extern "C" void Simple__GetScale(char* o, int ch)
{
    Vec3f v = PORT_F(Vec3f, ts_PopActor(o, ch, 0), 0x2c4);
    Vec3f* pv = &v;
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, pv->y);
    ts_PushFloat(o, ch, pv->z);
}

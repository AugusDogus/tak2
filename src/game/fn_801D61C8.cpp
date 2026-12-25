#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037C8B4[];
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the position vector of the channel's entry (a constant vector when there is none) as three floats.
extern "C" void Actor__GetPositionNoDist(char* o, int ch)
{
    Vec3f v;
    Vec3f* pv = &v;
    float k = lbl_8037C8B4[0];
    v.x = k;
    pv->y = k;
    pv->z = k;
    char* p = ts_PopActor(o, ch, 0);
    if (p) v = PORT_F(Vec3f, p, 0x34);
    ts_PushFloat(o, ch, v.x);
    ts_PushFloat(o, ch, pv->y);
    ts_PushFloat(o, ch, pv->z);
}

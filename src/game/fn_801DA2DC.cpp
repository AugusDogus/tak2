#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
float fn_80207A54(char* g, F32* v);
void ts_PushFloat(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// As Simple__GetDistanceSquaredToTarget with two channel floats (x, z) and the owner's own height (+0x38) as y.
extern "C" void Simple__GetXZDistanceSquaredToTarget(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    pv->y = PORT_F(F32, g, 0x38);
    ts_PushFloat(o, ch, fn_80207A54(g, &v.x));
}

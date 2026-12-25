#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
float fn_80207A54(char* g, F32* v);
void ts_PushFloat(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// Pushes the value fn_80207A54 computes for a vector read from the channel (z first).
extern "C" void Simple__GetDistanceSquaredToTarget(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, fn_80207A54(PORT_F(char*, o, 0xc8), &v.x));
}

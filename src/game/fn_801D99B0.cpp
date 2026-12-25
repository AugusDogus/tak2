#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_8020794C(char* g, F32* v, F32* out);
void ts_PushFloat(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// Passes a vector read from the channel (z first) to fn_8020794C and pushes the three floats it returns.
extern "C" void Simple__GetVectorAwayFromTarget(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    V3 out;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    fn_8020794C(PORT_F(char*, o, 0xc8), &v.x, &out.x);
    ts_PushFloat(o, ch, out.x);
    ts_PushFloat(o, ch, out.y);
    ts_PushFloat(o, ch, out.z);
}

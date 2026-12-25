#include "port/types.h"
extern "C" {
extern F32 lbl_8037C998[];
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
int fn_80206B40(char* g, F32* v, float f1, float f2, int flag);
}
struct V3 { F32 x, y, z; };
// Passes a flag, a float and a vector (z first) from the channel to fn_80206B40.
extern "C" void Simple__ScaleToTarget(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    float f = ts_PopFloat(o, ch);
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    fn_80206B40(PORT_F(char*, o, 0xc8), &v.x, f, lbl_8037C998[0], flag);
}

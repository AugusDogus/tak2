#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
}
struct V3 { F32 x, y, z; };
// Sets the entry's target point (+0x3dc) from a channel vector (x first) and marks it set (+0x3d8).
extern "C" void Simple__SetCarrierOrientToBone(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    char* e = ts_PopActor(o, ch, 0);
    v.x = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    pv->z = ts_PopFloat(o, ch);
    PORT_F(V3, e, 0x3dc) = v;
    PORT_F(S32, e, 0x3d8) = 1;
}

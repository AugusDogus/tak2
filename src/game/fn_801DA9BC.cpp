#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_802068F8(char* g, F32* v);
}
struct V3 { F32 x, y, z; };
// Passes a vector read from the channel (z first) to fn_802068F8 with the owner's block.
extern "C" void Simple__SetSourceScale(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    fn_802068F8(PORT_F(char*, o, 0xc8), &v.x);
}

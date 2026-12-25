#include "port/types.h"
extern "C" {
extern F32 lbl_8037C95C[];
float ts_PopFloat(void* o, int ch);
void fn_80206514(char* g, F32* v, float f1, float f2);
}
struct V3 { F32 x, y, z; };
// Reads a float and a vector (z first) from the channel and passes them to fn_80206514.
extern "C" void Simple__YRotateToFaceAwayFromTarget(char* o, int ch)
{
    float f = ts_PopFloat(o, ch);
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    fn_80206514(PORT_F(char*, o, 0xc8), &v.x, f, lbl_8037C95C[0]);
}

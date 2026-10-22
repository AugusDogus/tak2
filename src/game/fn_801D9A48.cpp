#include "port/types.h"
extern "C" {
extern F32 lbl_8037C958[];
float fn_802AB6B8(void* o, int ch);
void fn_80206454(char* g, F32* v, float f1, float f2);
}
struct V3 { F32 x, y, z; };
// Reads a float and a vector (z first) from the channel and passes them to fn_80206454.
extern "C" void fn_801D9A48(char* o, int ch)
{
    float f = fn_802AB6B8(o, ch);
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_80206454(PORT_F(char*, o, 0xc8), &v.x, f, lbl_8037C958[0]);
}

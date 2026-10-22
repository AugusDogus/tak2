#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_8020794C(char* g, F32* v, F32* out);
void fn_802AB5A4(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// Passes a vector read from the channel (z first) to fn_8020794C and pushes the three floats it returns.
extern "C" void fn_801D99B0(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    V3 out;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_8020794C(PORT_F(char*, o, 0xc8), &v.x, &out.x);
    fn_802AB5A4(o, ch, out.x);
    fn_802AB5A4(o, ch, out.y);
    fn_802AB5A4(o, ch, out.z);
}

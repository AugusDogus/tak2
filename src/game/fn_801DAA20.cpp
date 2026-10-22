#include "port/types.h"
extern "C" {
extern F32 lbl_8037C998[];
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
void fn_80206B40(char* g, F32* v, float f1, float f2, int flag);
}
struct V3 { F32 x, y, z; };
// Passes a flag, a float and a vector (z first) from the channel to fn_80206B40.
extern "C" void fn_801DAA20(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    float f = fn_802AB6B8(o, ch);
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_80206B40(PORT_F(char*, o, 0xc8), &v.x, f, lbl_8037C998[0], flag);
}

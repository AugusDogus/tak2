#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
float fn_80207A54(char* g, F32* v);
void fn_802AB5A4(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// As fn_801DA26C with two channel floats (x, z) and the owner's own height (+0x38) as y.
extern "C" void fn_801DA2DC(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    char* g = PORT_F(char*, o, 0xc8);
    pv->y = PORT_F(F32, g, 0x38);
    fn_802AB5A4(o, ch, fn_80207A54(g, &v.x));
}

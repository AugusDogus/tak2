#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
float fn_80207A54(char* g, F32* v);
void fn_802AB5A4(void* o, int ch, float v);
}
struct V3 { F32 x, y, z; };
// Pushes the value fn_80207A54 computes for a vector read from the channel (z first).
extern "C" void fn_801DA26C(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, fn_80207A54(PORT_F(char*, o, 0xc8), &v.x));
}

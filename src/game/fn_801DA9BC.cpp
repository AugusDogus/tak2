#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_802068F8(char* g, F32* v);
}
struct V3 { F32 x, y, z; };
// Passes a vector read from the channel (z first) to fn_802068F8 with the owner's block.
extern "C" void fn_801DA9BC(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_802068F8(PORT_F(char*, o, 0xc8), &v.x);
}

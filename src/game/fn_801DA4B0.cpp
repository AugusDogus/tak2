#include "port/types.h"
extern "C" float fn_802AB6B8(void* o, int ch);
struct V3 { F32 x, y, z; };
// Sets the owner's block target point (+0x3c4) from a channel vector (z first).
extern "C" void fn_801DA4B0(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    PORT_F(V3, PORT_F(char*, o, 0xc8), 0x3c4) = v;
}

#include "port/types.h"
extern "C" float fn_802AB6B8(void* o, int ch);
struct V3 { F32 x, y, z; };
// Sets the vector (+0x28) of the owner's target (+0x584) from a channel vector (z first).
extern "C" void fn_801DDE70(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = fn_802AB6B8(o, ch);
    pv->y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    char* t = PORT_F(char*, PORT_F(char*, o, 0xc8), 0x584);
    if (t) PORT_F(V3, t, 0x28) = v;
}

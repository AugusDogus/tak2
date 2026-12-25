#include "port/types.h"
extern "C" float ts_PopFloat(void* o, int ch);
struct V3 { F32 x, y, z; };
// Sets the owner's block vector (+0x70) from a channel vector (z first).
extern "C" void Floater__SetAngularVelocity(char* o, int ch)
{
    V3 v;
    V3* pv = &v;
    pv->z = ts_PopFloat(o, ch);
    pv->y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    PORT_F(V3, PORT_F(char*, o, 0xc8), 0x70) = v;
}

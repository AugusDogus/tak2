#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_8023C734(char* p, F32* v);
}
struct V3 { F32 x, y, z; };
// Reads three float arguments of the channel (z first) and passes the vector to fn_8023C734.
extern "C" void Actor__SetLightColor(char* o, int ch)
{
    V3 v;
    v.z = ts_PopFloat(o, ch);
    v.y = ts_PopFloat(o, ch);
    v.x = ts_PopFloat(o, ch);
    fn_8023C734(PORT_F(char*, o, 0xc8), &v.x);
}

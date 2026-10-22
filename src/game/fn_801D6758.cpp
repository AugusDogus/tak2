#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
void fn_8023C734(char* p, F32* v);
}
struct V3 { F32 x, y, z; };
// Reads three float arguments of the channel (z first) and passes the vector to fn_8023C734.
extern "C" void fn_801D6758(char* o, int ch)
{
    V3 v;
    v.z = fn_802AB6B8(o, ch);
    v.y = fn_802AB6B8(o, ch);
    v.x = fn_802AB6B8(o, ch);
    fn_8023C734(PORT_F(char*, o, 0xc8), &v.x);
}

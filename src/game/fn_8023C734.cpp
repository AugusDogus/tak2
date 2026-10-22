#include "port/types.h"
struct V3 { S32 x, y, z; };
extern "C" void fn_8023C810(void* o);
// When the vector differs from the stored one (+0xbc) stores it, marks the change (+0xb8 = 0x1f) and updates.
extern "C" void fn_8023C734(char* o, V3* p)
{
    F32* f = (F32*)p;
    if (f[0] != PORT_F(F32, o, 0xbc) || f[1] != PORT_F(F32, o, 0xc0) || f[2] != PORT_F(F32, o, 0xc4)) {
        PORT_F(V3, o, 0xbc) = *p;
        PORT_F(S16, o, 0xb8) = 0x1f;
        fn_8023C810(o);
    }
}

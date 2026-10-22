#include "port/types.h"
#include "math/vec.h"
extern "C" void fn_802098AC(void* o);
// When active: snapshots the position (+0x34) and the vector at +0x64, copies the mode and the buffer's value.
extern "C" void fn_801E3D9C(char* o)
{
    if (PORT_F(S32, o, 0x250)) {
        fn_802098AC(o);
        PORT_F(Vec3f, o, 0x4c0) = PORT_F(Vec3f, o, 0x34);
        PORT_F(Vec3f, o, 0x4cc) = PORT_F(Vec3f, o, 0x64);
        char* q = PORT_F(char*, o, 0x4d8);
        PORT_F(S32, o, 0x4bc) = PORT_F(S32, o, 0x4b8);
        if (q) PORT_F(F32, q, 0x3c) = PORT_F(F32, q, 0x38);
    }
}

#include "port/types.h"
extern "C" {
extern F32 lbl_8037F268[], lbl_8037F26C[];
extern char OrbitCamera__vtable[];
}
// Constructor: table pointer, zeroed fields and the float defaults.
extern "C" char* OrbitCamera__ctor(char* o)
{
    float k = lbl_8037F268[0];
    float k2 = lbl_8037F26C[0];
    int z = 0;
    PORT_F(char*, o, 0xc) = OrbitCamera__vtable;
    char* a = o + 0x20;
    PORT_F(F32, o, 0x18) = k2;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    PORT_F(S32, o, 0x1c) = z;
    PORT_F(F32, o, 0x10) = k;
    PORT_F(F32, o, 0x14) = k;
    PORT_F(F32, o, 0x20) = k;
    PORT_F(F32, a, 4) = k;
    PORT_F(F32, a, 8) = k;
    return o;
}

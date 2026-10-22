#include "port/types.h"
extern "C" {
extern F32 lbl_8037F144[], lbl_8037F148[], lbl_8037F14C[];
extern char lbl_8037F538[];
}
// Constructor: table pointer, zeroed fields and the float defaults.
extern "C" char* fn_80215EE4(char* o)
{
    float k = lbl_8037F144[0];
    int z = 0;
    PORT_F(char*, o, 0xc) = lbl_8037F538;
    char* a = o + 0x10;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    char* b = o + 0x1c;
    PORT_F(S32, o, 8) = z;
    PORT_F(F32, o, 0x10) = k;
    char* c = o + 0x28;
    PORT_F(F32, a, 4) = k;
    PORT_F(F32, a, 8) = k;
    float k2 = lbl_8037F148[0];
    PORT_F(F32, o, 0x1c) = k;
    PORT_F(F32, b, 8) = k2;
    PORT_F(F32, o, 0x28) = k;
    float k3 = lbl_8037F14C[0];
    PORT_F(F32, b, 4) = k;
    PORT_F(F32, c, 8) = k;
    PORT_F(F32, c, 4) = k3;
    return o;
}

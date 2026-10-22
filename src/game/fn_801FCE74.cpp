#include "port/types.h"
extern "C" {
extern F32 lbl_8037CE88[];
extern F32 lbl_8037CE8C[];
extern char lbl_8037E7E8[];
}
// Constructor: clears the fields and sets the defaults.
extern "C" void fn_801FCE74(char* o)
{
    float k0 = lbl_8037CE88[0];
    int z = 0;
    int one = 1;
    char* t = lbl_8037E7E8;
    float k1 = lbl_8037CE8C[0];
    char* a = o + 0x50;
    PORT_F(char*, o, 0xa0) = t;
    char* b = o + 0x44;
    PORT_F(F32, o, 0x24) = k0;
    char* c = o + 0x38;
    PORT_F(S32, o, 0x9c) = one;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    PORT_F(S32, o, 0xc) = z;
    PORT_F(S32, o, 0x10) = z;
    PORT_F(S32, o, 0x14) = z;
    PORT_F(F32, o, 0x1c) = k0;
    PORT_F(S32, o, 0x78) = z;
    PORT_F(S32, o, 0x7c) = z;
    PORT_F(S32, o, 0x80) = z;
    PORT_F(S32, o, 0x84) = one;
    PORT_F(S32, o, 0x88) = one;
    PORT_F(S32, o, 0x8c) = z;
    PORT_F(S32, o, 0x90) = z;
    PORT_F(S32, o, 0x94) = z;
    PORT_F(S32, o, 0x98) = z;
    PORT_F(F32, o, 0x50) = k0;
    PORT_F(F32, a, 8) = k0;
    PORT_F(F32, a, 4) = k0;
    PORT_F(F32, o, 0x34) = k1;
    PORT_F(S32, o, 0x74) = z;
    PORT_F(F32, o, 0x5c) = k1;
    PORT_F(F32, o, 0x2c) = k1;
    PORT_F(F32, o, 0x28) = k1;
    PORT_F(F32, o, 0x24) = k1;
    PORT_F(F32, o, 0x30) = k1;
    PORT_F(F32, o, 0x64) = k0;
    PORT_F(F32, o, 0x70) = k0;
    PORT_F(F32, o, 0x44) = k0;
    PORT_F(F32, b, 8) = k0;
    PORT_F(F32, b, 4) = k0;
    PORT_F(F32, o, 0x38) = k0;
    PORT_F(F32, c, 8) = k0;
    PORT_F(F32, c, 4) = k0;
}

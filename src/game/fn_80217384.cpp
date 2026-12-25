#include "port/types.h"
extern "C" {
extern F32 lbl_8037F1FC[], lbl_8037F200[];
extern char GeneralCamera__vtable[];
}
// Constructor: table pointer, zeroed fields and the float defaults.
extern "C" char* GeneralCamera__ctor(char* o)
{
    float k = 0.0f;
    float k2 = 1.0f;
    int z = 0;
    PORT_F(char*, o, 0xc) = GeneralCamera__vtable;
    char* a = o + 0x20;
    PORT_F(S32, o, 0) = z;
    char* b = o + 0x2c;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    char* c = o + 0x14;
    PORT_F(S32, o, 0x10) = z;
    char* d = o + 0x38;
    PORT_F(F32, o, 0x20) = k;
    PORT_F(F32, a, 4) = k;
    PORT_F(F32, a, 8) = k2;
    PORT_F(F32, o, 0x2c) = k2;
    PORT_F(F32, b, 4) = k;
    PORT_F(F32, b, 8) = k;
    PORT_F(F32, o, 0x14) = k;
    PORT_F(F32, c, 4) = k;
    PORT_F(F32, c, 8) = k;
    PORT_F(F32, o, 0x38) = k;
    PORT_F(F32, d, 4) = k2;
    PORT_F(F32, d, 8) = k;
    return o;
}

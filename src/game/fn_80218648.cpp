#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_8037F3A8[];
extern F32 lbl_8037F280[], lbl_8037F284[], lbl_8037F288[], lbl_8037F28C[];
void fn_80218B4C(void* o);
}
// Constructor: table pointer, zeroed header, defaults and the vector copies.
extern "C" char* fn_80218648(char* o)
{
    int z = 0;
    PORT_F(char*, o, 0xc) = lbl_8037F3A8;
    PORT_F(S32, o, 0x34) = z;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    fn_80218B4C(o);
    float a = lbl_8037F280[0];
    float b = lbl_8037F284[0];
    float c = lbl_8037F288[0];
    PORT_F(F32, o, 0x10) = a;
    PORT_F(F32, o, 0x18) = c;
    PORT_F(F32, o, 0x14) = b;
    PORT_F(Vec3f, o, 0x1c) = PORT_F(Vec3f, o, 0x10);
    PORT_F(F32, o, 0x28) = a;
    PORT_F(F32, o, 0x30) = lbl_8037F28C[0];
    PORT_F(F32, o, 0x2c) = b;
    return o;
}

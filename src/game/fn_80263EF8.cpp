#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_80381CF0[], lbl_80381CF4[], lbl_80381CF8[], lbl_80381CFC[]; }
// Initialises the parameter block.
extern "C" char* Sound3DParams__SetDefaults(char* o)
{
    float a = lbl_80381CF0[0];
    float b = lbl_80381CF8[0];
    float c = lbl_80381CF4[0];
    int z = 0;
    float d = lbl_80381CFC[0];
    PORT_F(F32, o, 0) = a;
    PORT_F(F32, o, 0xc) = b;
    PORT_F(F32, o, 4) = a;
    PORT_F(F32, o, 8) = c;
    PORT_F(F32, o, 0x10) = b;
    PORT_F(F32, o, 0x18) = d;
    PORT_F(S32, o, 0x1c) = 0x21;
    PORT_F(S32, o, 0x14) = z;
    PORT_F(S32, o, 0x20) = z;
    PORT_F(S32, o, 0x28) = z;
    PORT_F(S32, o, 0x24) = 200;
    return o;
}

#include "port/types.h"
extern "C" { extern F32 lbl_8037CB2C[]; }
// True when the object at +0x40c has a value other than the constant and its flag at +0x80 is clear (and the owner flag is set).
extern "C" int fn_801E3D34(char* o)
{
    if (!PORT_F(S32, o, 0x4b0)) return 0;
    char* p = o + 0x40c;
    if (PORT_F(F32, p, 0x2c) == lbl_8037CB2C[0]) return 0;
    return PORT_F(S32, p, 0x80) == 0;
}

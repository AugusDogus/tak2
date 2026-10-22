#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern F32 lbl_80381D78[]; }
// Clears the record.
extern "C" void fn_8026553C(char* o)
{
    float k = lbl_80381D78[0];
    int z = 0;
    PORT_F(char, o, 0) = 0;
    PORT_F(S32, o, 0x20) = z;
    PORT_F(F32, o, 0x24) = k;
    PORT_F(S32, o, 0x2c) = z;
    PORT_F(S32, o, 0x28) = z;
    PORT_F(F32, o, 0x34) = k;
    PORT_F(F32, o, 0x30) = k;
}

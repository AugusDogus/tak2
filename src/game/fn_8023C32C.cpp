#include "port/types.h"
extern "C" { extern F32 lbl_8038042C[], lbl_80380430[], lbl_80380434[]; }
// Initialises the state defaults.
extern "C" void fn_8023C32C(char* o)
{
    float a = lbl_8038042C[0];
    float b = lbl_80380430[0];
    int one = 1;
    float c = lbl_80380434[0];
    PORT_F(F32, o, 0xc4) = a;
    PORT_F(S32, o, 0xd0) = one;
    PORT_F(F32, o, 0xd4) = b;
    PORT_F(S32, o, 0x100) = one;
    PORT_F(F32, o, 0x104) = c;
    PORT_F(S16, o, 0xb8) = -1;
    PORT_F(F32, o, 0xc8) = a;
    PORT_F(F32, o, 0xcc) = a;
    PORT_F(F32, o, 0xe8) = a;
    PORT_F(F32, o, 0xec) = a;
    PORT_F(F32, o, 0xf0) = a;
    PORT_F(F32, o, 0xbc) = a;
    PORT_F(F32, o, 0xc0) = a;
}

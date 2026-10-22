#include "port/types.h"
extern "C" { extern F32 lbl_8037DCCC[]; }
// Clears the three counters and the two vectors (+0x70, +0x2b8) and the flag at +0x218.
extern "C" void fn_8020B4F8(char* o)
{
    int z = 0;
    PORT_F(S32, o, 0x20c) = z;
    char* a = o + 0x70;
    PORT_F(S32, o, 0x210) = z;
    char* b = o + 0x2b8;
    PORT_F(S32, o, 0x214) = z;
    float k = lbl_8037DCCC[0];
    PORT_F(F32, o, 0x70) = k;
    PORT_F(F32, a, 4) = k;
    PORT_F(F32, a, 8) = k;
    PORT_F(F32, o, 0x2b8) = k;
    PORT_F(F32, b, 4) = k;
    PORT_F(F32, b, 8) = k;
    PORT_F(S32, o, 0x218) = z;
}

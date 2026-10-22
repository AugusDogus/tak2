#include "port/types.h"
extern "C" { extern F32 lbl_80405740, lbl_8040573C, lbl_80405744, lbl_80405738, lbl_8040574C, lbl_80405748; }
// Copies the six global floats into +0x38..+0x4c.
extern "C" void fn_80218B4C(char* o)
{
    float a = lbl_80405740;
    float b = lbl_8040573C;
    float c = lbl_80405744;
    float d = lbl_80405738;
    float e = lbl_8040574C;
    float f = lbl_80405748;
    PORT_F(F32, o, 0x4c) = f;
    PORT_F(F32, o, 0x3c) = b;
    PORT_F(F32, o, 0x40) = c;
    PORT_F(F32, o, 0x44) = d;
    PORT_F(F32, o, 0x48) = e;
    PORT_F(F32, o, 0x38) = a;
}

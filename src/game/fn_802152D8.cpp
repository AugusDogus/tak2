#include "port/types.h"
extern "C" { extern F32 lbl_8037F00C[]; }
// Resets the four floats to the constant.
extern "C" void fn_802152D8(char* o)
{
    float k = lbl_8037F00C[0];
    PORT_F(F32, o, 0xc4) = k;
    PORT_F(F32, o, 0xc8) = k;
    PORT_F(F32, o, 0xcc) = k;
    PORT_F(F32, o, 0xd0) = k;
}

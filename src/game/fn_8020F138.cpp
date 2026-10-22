#include "port/types.h"
extern "C" { extern F32 lbl_8037ED7C[], lbl_8037ED80[]; }
// Initialises the four floats.
extern "C" void fn_8020F138(char* o)
{
    float a = lbl_8037ED7C[0];
    float b = lbl_8037ED80[0];
    PORT_F(F32, o, 0xc) = b;
    PORT_F(F32, o, 0) = a;
    PORT_F(F32, o, 4) = a;
    PORT_F(F32, o, 8) = a;
}

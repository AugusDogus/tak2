#include "port/types.h"
extern "C" { extern char lbl_8037DDB8[]; extern F32 lbl_8037D334[]; }
// Constructor: sets the table pointer and the three floats to the constant; returns the object.
extern "C" char* fn_80201A4C(char* o)
{
    float k = lbl_8037D334[0];
    PORT_F(char*, o, 0) = lbl_8037DDB8;
    PORT_F(F32, o, 4) = k;
    PORT_F(F32, o, 8) = k;
    PORT_F(F32, o, 0xc) = k;
    return o;
}

#include "port/types.h"
extern "C" { extern char lbl_803814A8[]; }
// Constructor: table pointer at +8, the owner at +4 and a cleared slot; returns the object.
extern "C" char* fn_8023DE0C(char* o, int a)
{
    PORT_F(char*, o, 8) = lbl_803814A8;
    PORT_F(S32, o, 4) = a;
    PORT_F(S32, o, 0) = 0;
    return o;
}

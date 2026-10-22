#include "port/types.h"
// Stores three fields.
extern "C" void fn_8021764C(char* o, int a, int b, int c)
{
    PORT_F(S32, o, 0x10) = a;
    PORT_F(S32, o, 0x14) = b;
    PORT_F(S32, o, 0x38) = c;
}

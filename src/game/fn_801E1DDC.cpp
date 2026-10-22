#include "port/types.h"
// Stores whether the first word is non-zero at +0x264 of the second argument.
extern "C" void fn_801E1DDC(char* a, char* b)
{
    int f = 1;
    if (PORT_F(S32, a, 0) == 0) f = 0;
    PORT_F(S32, b, 0x264) = f;
}

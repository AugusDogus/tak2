#include "port/types.h"
// Initialises the first, third and fourth words.
extern "C" void fn_801E1D20(char* o, int v)
{
    PORT_F(S32, o, 0) = v;
    PORT_F(S32, o, 12) = 1;
    PORT_F(S32, o, 8) = 0;
}

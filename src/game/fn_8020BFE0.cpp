#include "port/types.h"
// Stores the value at +0x16c and sets +0x24 to 1 when non-zero, else 0.
extern "C" void fn_8020BFE0(char* o, int v)
{
    PORT_F(S32, o, 0x16c) = v;
    if (v) PORT_F(S32, o, 0x24) = 1;
    else PORT_F(S32, o, 0x24) = v;
}

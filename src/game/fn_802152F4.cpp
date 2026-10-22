#include "port/types.h"
extern "C" void fn_802152D8(void* o);
// Stores the flag at +0xd4; resets the floats when clearing it.
extern "C" void fn_802152F4(char* o, int v)
{
    PORT_F(S32, o, 0xd4) = v;
    if (!v) fn_802152D8(o);
}

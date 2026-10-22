#include "port/types.h"
// Swaps in the new value at +0x28; returns the old one.
extern "C" float fn_802118D4(char* o, float v)
{
    float old = PORT_F(F32, o, 0x28);
    PORT_F(F32, o, 0x28) = v;
    return old;
}

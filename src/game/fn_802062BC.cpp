#include "port/types.h"
extern "C" void fn_80205B5C(void* o, float a, float b, float c);
// Turns by the argument relative to the current angle at +0x2a4.
extern "C" void fn_802062BC(char* o, float a, float b, float c)
{
    fn_80205B5C(o, PORT_F(F32, o, 0x2a4) + a, b, c);
}

#include "port/types.h"
extern "C" void fn_802378C0(void* p);
// Constructor: clears the fields and initialises the member at +0x28.
extern "C" char* fn_802355B8(char* o)
{
    int z = 0;
    PORT_F(S32, o, 0x1c) = z;
    char* a = o + 0x1c;
    PORT_F(S32, a, 8) = z;
    PORT_F(S32, a, 4) = z;
    fn_802378C0(o + 0x28);
    PORT_F(S32, o, 0x18) = z;
    PORT_F(S32, o, 0) = z;
    PORT_F(S32, o, 4) = z;
    PORT_F(S32, o, 8) = z;
    PORT_F(char, o, 0x10) = z;
    PORT_F(S32, o, 0x14) = z;
    return o;
}

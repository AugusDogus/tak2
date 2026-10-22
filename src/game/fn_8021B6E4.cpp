#include "port/types.h"
extern "C" {
void fn_802198D0(void* o);
void fn_80237434(void* p, int v);
}
// Initialises the object once (bit 0 of +0x20) and refreshes the member at +0x28.
extern "C" void fn_8021B6E4(char* o)
{
    if (PORT_F(S32, o, 0x20) & 1) {} else fn_802198D0(o);
    fn_80237434(o + 0x28, 1);
}

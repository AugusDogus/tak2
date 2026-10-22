#include "port/types.h"
extern "C" {
void fn_8022BB40(void* o);
void fn_80237434(void* p, int v);
}
// Prepares the object (once) and refreshes the member at +0x28.
extern "C" void fn_80230478(char* o)
{
    if (PORT_F(S32, o, 0x20) & 1) {} else fn_8022BB40(o);
    fn_80237434(o + 0x28, 1);
}

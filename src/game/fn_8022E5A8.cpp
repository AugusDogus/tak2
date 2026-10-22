#include "port/types.h"
extern "C" {
void fn_8022BB40(void* o);
void fn_8022E5F4(void* o);
}
// Prepares the object (once) and returns the sub-object at +0x80.
extern "C" char* fn_8022E5A8(char* o)
{
    int f = PORT_F(S32, o, 0x20);
    if (f & 2) {} else {
        if (f & 1) {} else fn_8022BB40(o);
        fn_8022E5F4(o);
    }
    return o + 0x80;
}

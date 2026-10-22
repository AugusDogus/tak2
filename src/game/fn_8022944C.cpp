#include "port/types.h"
extern "C" void fn_80229394(void* o, int c);
// Constructor wrapper: base init with the last argument, then stores the two fields.
extern "C" char* fn_8022944C(char* o, int a, int b, int c)
{
    fn_80229394(o, c);
    PORT_F(S32, o, 0x20) = a;
    PORT_F(S32, o, 0x24) = b;
    return o;
}

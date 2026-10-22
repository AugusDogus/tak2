#include "port/types.h"
extern "C" void fn_80246434(void* o, int v);
// Forwards the value at +0x1c.
extern "C" void fn_80246550(char* o)
{
    fn_80246434(o, PORT_F(S32, o, 0x1c));
}

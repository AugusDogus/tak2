#include "port/types.h"
extern "C" void fn_8024A03C(void* m);
// Updates the member at +0x40c unless in state 3.
extern "C" void fn_80201694(char* o)
{
    if (PORT_F(S32, o, 0x630) != 3) fn_8024A03C(o + 0x40c);
}

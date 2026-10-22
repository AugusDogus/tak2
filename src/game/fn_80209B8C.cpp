#include "port/types.h"
// Clears +0x208 when active.
extern "C" void fn_80209B8C(char* o)
{
    if (PORT_F(S32, o, 0x250)) PORT_F(S32, o, 0x208) = 0;
}

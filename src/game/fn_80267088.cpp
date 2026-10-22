#include "port/types.h"
#include "game/vtab.h"
// Swaps the two words at +0x10 and +0x14.
extern "C" void fn_80267088(int unused, char* p)
{
    int a = PORT_F(S32, p, 0x10);
    int b = PORT_F(S32, p, 0x14);
    PORT_F(S32, p, 0x14) = a;
    PORT_F(S32, p, 0x10) = b;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_8020CB54(int a, int b);
// Stores a + a random value in [x/2, x) (x = +0x14) at +0x18.
extern "C" void fn_80268564(char* o, int a)
{
    int x = PORT_F(S32, o, 0x14);
    a += fn_8020CB54((unsigned)x >> 1, x);
    PORT_F(S32, o, 0x18) = a;
}

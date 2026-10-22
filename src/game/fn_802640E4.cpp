#include "port/types.h"
#include "game/vtab.h"
// Stores the three fields (flag at +0x6c).
extern "C" void fn_802640E4(char* o, int a, int b)
{
    PORT_F(S32, o, 0x6c) = 1;
    PORT_F(S32, o, 0x94) = a;
    PORT_F(S32, o, 0xa4) = b;
}

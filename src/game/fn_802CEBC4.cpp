#include "port/types.h"
#include "game/vtab.h"
struct O { char a[0xaaf8 - 0x38 + 0x38 - 0x38 - 0x0]; };
extern "C" void fn_802CEBC4(char* o)
{
    char* p = o + 0x10000;
    GFN(void, f, (int, int)) = PORT_FNAT(void, (int, int), p, -0x5508);   // guest callback cell
    if (f) f(PORT_F(S32, p, -0x5544), PORT_F(S32, p, -0x5504));
}

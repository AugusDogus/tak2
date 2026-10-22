#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802CF1E4(char* o, int v)
{
    char* p = o + 0x10000;
    GFN(void, f, (int, int)) = PORT_FNAT(void, (int, int), p, -0x5508);   // guest callback cell
    PORT_F(S32, p, -0x559c) = v;
    if (f) f(v, PORT_F(S32, p, -0x5504));
}

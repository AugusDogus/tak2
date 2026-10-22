#include "port/types.h"
// Sets or clears bit n of the mask at +0x10f8 and notifies the callback (+0x10fc); returns 0 when n is out of range.
extern "C" int fn_8021D2EC(char* o, unsigned n, int on)
{
    if (n > 31) return 0;
    unsigned m = 1u << n;
    if (on) PORT_F(U32, o, 0x10f8) = PORT_F(U32, o, 0x10f8) | m;
    else PORT_F(U32, o, 0x10f8) = PORT_F(U32, o, 0x10f8) & ~m;
    if (PORT_F(S32, o, 0x10fc)) ((void (*)(unsigned, int, int))PORT_F(void*, o, 0x10fc))(n, on, PORT_F(S32, o, 0x1100));
    return 1;
}

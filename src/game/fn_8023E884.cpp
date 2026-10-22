#include "port/types.h"
#include "game/vtab.h"
struct El { char d[0x34]; El() {} };
// Allocates the element array for n > 1 entries (+8 count, +0xc array); returns whether it succeeded.
extern "C" int fn_8023E884(char* o, int n)
{
    if (n <= 1) return 0;
    PORT_F(S32, o, 8) = n;
    El* m = new El[n];
    PORT_F(El*, o, 0xc) = m;
    int r = 0;
    if (m) r = 1;
    return r;
}

#include "port/types.h"
#include "game/vtab.h"
// Index of the pair (a, b) (a <= b after ordering) in a triangular table of n columns (+0x1c); -1 when a is out of range (+0x18).
extern "C" int fn_80256D58(char* o, int a, int b)
{
    if (a > b) {
        int t = a;
        a = b;
        b = t;
    }
    if (a < PORT_F(S32, o, 0x18)) return b + ((a * (PORT_F(S32, o, 0x1c) * 2 - a - 1)) >> 1);
    return -1;
}

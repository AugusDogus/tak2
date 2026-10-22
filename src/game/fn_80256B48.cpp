#include "port/types.h"
#include "game/vtab.h"
// Index of the pair of table entries i, j (translated through +0x20) in a triangular table of n columns (+0x1c); -1 when out of range.
extern "C" int fn_80256B48(char* o, int i, int j)
{
    if (i >= 0 && i < PORT_F(S32, o, 0x1c) && j >= 0 && j < PORT_F(S32, o, 0x1c)) {
        int n = PORT_F(S32, o, 0x1c);
        S32* t = PORT_F(S32*, o, 0x20);
        int b = t[j];
        int a = t[i];
        if (a > b) {
            int x = a;
            a = b;
            b = x;
        }
        if (a < PORT_F(S32, o, 0x18)) return b + ((a * (n * 2 - a - 1)) >> 1);
    }
    return -1;
}

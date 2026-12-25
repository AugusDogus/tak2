#include "port/types.h"
// Index of the pair of table entries i, j (translated through +0x20) in a triangular table of n columns (+0x1c); -1 when out of range.
struct PairTable {
    char pad[0x18];
    S32 rows;    // 0x18
    S32 columns; // 0x1c
    GP(S32) map; // 0x20
};
extern "C" int fn_80256B48(PairTable* o, int i, int j)
{
    if (i < 0 || i >= o->columns || j < 0 || j >= o->columns) return -1;
    int a = o->map[i];
    int b = o->map[j];
    if (a > b) {
        int x = a;
        a = b;
        b = x;
    }
    if (a >= o->rows) return -1;
    return b + ((a * ((o->columns << 1) - a - 1)) >> 1);
}

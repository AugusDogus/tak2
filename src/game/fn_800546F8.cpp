#include "port/types.h"
struct Btn { S32 a, b; };
struct Pad { Btn btn[26]; };
struct Rec {
    GP(Pad) pad;
    char p4[0x98 - 4];
    S32 map[26];
    S32 latched[26];
    S32 x168[26];
};
#define CUR(b, m) ((Pad*)((S32*)(b)->btn + 1))->btn[m].a

// Map logical button i to pad button m (button 7 cannot be latched).
extern "C" void fn_800546F8(Rec* r, int i, int m, int latch) {
    if (i == 7 && latch) return;
    r->map[i] = m;
    r->latched[i] = latch;
}

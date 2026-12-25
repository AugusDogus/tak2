// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct { char pad[0x18]; S32 limit; S32 count; GP(S32) table; } SurfacePairMap;
int SurfacePairMap__GetCompactPairIndex(SurfacePairMap *self, int a, int b) {
    int t;
    if (a > b) {
        t = a;
        a = b;
        b = t;
    }
    if (a >= self->limit) {
        return -1;
    }
    return b + ((a * ((self->count << 1) - a - 1)) >> 1);
}
}

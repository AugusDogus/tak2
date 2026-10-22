#include "port/types.h"
struct M { F32 m[16]; };
extern "C" float lbl_8037ED30[];
extern "C" float lbl_8037ED34[];
extern "C" int fn_8020EA44(M* a, M* o) {
    float z = lbl_8037ED30[0];
    o->m[0] = a->m[0];
    o->m[1] = a->m[4];
    o->m[3] = z;
    o->m[2] = a->m[8];
    o->m[4] = a->m[1];
    o->m[5] = a->m[5];
    o->m[7] = z;
    o->m[6] = a->m[9];
    o->m[8] = a->m[2];
    o->m[9] = a->m[6];
    o->m[11] = z;
    o->m[10] = a->m[10];
    o->m[12] = -a->m[12] * a->m[0] - a->m[13] * a->m[1] - a->m[14] * a->m[2];
    o->m[13] = -a->m[12] * a->m[4] - a->m[13] * a->m[5] - a->m[14] * a->m[6];
    o->m[14] = -a->m[12] * a->m[8] - a->m[13] * a->m[9] - a->m[14] * a->m[10];
    o->m[15] = lbl_8037ED34[0];
    return 1;
}

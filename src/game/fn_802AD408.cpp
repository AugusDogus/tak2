// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct Bone { F32 m[4][4]; char pad[0xdc - 0x40]; U8 opacity; };
extern "C" int Bone__IsRenderable(Bone* b)
{
    if (b == 0) return 0;
    if (b->opacity == 0) return 0;
    if (__builtin_fabsf(b->m[0][0]) < 1e-7f) return 0;
    if (__builtin_fabsf(b->m[1][1]) < 1e-7f) return 0;
    return __builtin_fabsf(b->m[2][2]) >= 1e-7f;
}

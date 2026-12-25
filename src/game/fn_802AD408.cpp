// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000000=0x42c80000,0x81000014=0xc2c80000,0x81000028=0x42c80000,0x810000dc=0x01000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000000=0x42c80000,0x81000014=0xc2c80000,0x81000028=0,0x810000dc=0x01000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000000=0x42c80000,0x81000014=0,0x810000dc=0x01000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
struct Bone { F32 m[4][4]; char pad[0xdc - 0x40]; U8 opacity; };
extern "C" int fn_802AD408(Bone* b)
{
    if (b == 0) return 0;
    if (b->opacity == 0) return 0;
    if (__builtin_fabsf(b->m[0][0]) < 1e-7f) return 0;
    if (__builtin_fabsf(b->m[1][1]) < 1e-7f) return 0;
    return __builtin_fabsf(b->m[2][2]) >= 1e-7f;
}

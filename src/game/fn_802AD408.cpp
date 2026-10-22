// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000000=0x42c80000,0x81000014=0xc2c80000,0x81000028=0x42c80000,0x810000dc=0x01000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000000=0x42c80000,0x81000014=0xc2c80000,0x81000028=0,0x810000dc=0x01000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000000=0x42c80000,0x81000014=0,0x810000dc=0x01000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
struct O { F32 f0; char a[0x10]; F32 f14; char b[0x10]; F32 f28; char c[0xb0]; U8 dc; };
extern "C" { extern F32 lbl_803842EC[]; }
extern "C" int fn_802AD408(O* o)
{
    if (!o) return 0;
    if (!o->dc) return 0;
    float k = lbl_803842EC[0];
    if (__builtin_fabsf(o->f0) < k) return 0;
    if (__builtin_fabsf(o->f14) < k) return 0;
    return __builtin_fabsf(o->f28) >= k;
}

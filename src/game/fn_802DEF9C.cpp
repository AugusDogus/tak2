// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
struct O { F32 f0; F32 f4; char name[1]; };
extern "C" int fn_80190C20(const char*, const char*);  // strcmp
extern "C" int fn_802DEF9C(int u, O* o)
{
    if (__builtin_fabsf(o->f4) < 1e-7f || __builtin_fabsf(o->f0) < 1e-7f) return 0;
    if (fn_80190C20(o->name, "SIN") == 0) return 1;
    if (fn_80190C20(o->name, "COS") == 0) return 2;
    if (fn_80190C20(o->name, "NOISE") == 0) return 3;
    if (fn_80190C20(o->name, "FASTNOISE") == 0) return 4;
    if (fn_80190C20(o->name, "FASTSMOOTHNOISE") == 0) return 5;
    return 0;
}

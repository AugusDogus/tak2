#include "port/types.h"
struct O { F32 f0; F32 f4; char name[1]; };
extern "C" int strcasecmp(const char*, const char*);  // strcmp
extern "C" int fn_802DEF9C(int u, O* o)
{
    if (__builtin_fabsf(o->f4) < 1e-7f || __builtin_fabsf(o->f0) < 1e-7f) return 0;
    if (strcasecmp(o->name, "SIN") == 0) return 1;
    if (strcasecmp(o->name, "COS") == 0) return 2;
    if (strcasecmp(o->name, "NOISE") == 0) return 3;
    if (strcasecmp(o->name, "FASTNOISE") == 0) return 4;
    if (strcasecmp(o->name, "FASTSMOOTHNOISE") == 0) return 5;
    return 0;
}

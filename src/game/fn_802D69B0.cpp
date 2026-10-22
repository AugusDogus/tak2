#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; S32 v4; };
extern "C" int fn_802D6458(int a, int);
extern "C" int fn_802D69B0(O* o, int pa4)
{
    int r = fn_802D6458(o->v4, pa4);
    int v = -1;
    if (r == 0) return v;
    return 0;
}

#include "port/types.h"
#include "game/vtab.h"
struct O { S32 v0; S32 v4; VS3(a) virtual void s3(); };
extern "C" int fn_80273AA0(int a, int b, int c);
extern "C" int fn_802D9720(O* o, int a)
{
    o->s3();
    int r = fn_80273AA0(a, 0, 0);
    o->v4 = r;
    int res = 0;
    if (r) res = 1;
    return res;
}

#include "port/types.h"
#include "game/vtab.h"
struct E { S32 v0; char a[4]; U16 fl; };
extern "C" {
extern F32 lbl_80384010[];
E* fn_802A2830(int a, int b, int c, int d, int e, float k, float x, float y, float z);
}
extern "C" int fn_802A0DD4(int a, int b, int c, float x, float y, float z)
{
    float k = lbl_80384010[0];
    E* e = fn_802A2830(0, -1, a, b, c, k, x, y, z);
    int r;
    if (e) {
        e->fl = e->fl | 0x403;
        r = e->v0;
    } else r = 0;
    return r;
}

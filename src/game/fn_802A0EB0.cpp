#include "port/types.h"
#include "game/vtab.h"
struct E { S32 v0; char a[4]; U16 fl; char b[0x16]; S32 v20; S32 v24; };
extern "C" {
extern F32 lbl_80384014[];
int fn_8028E860(int a, int);
E* fn_802A2830(int a, int b, int c, int d, int e, float f, float x, float y, float z);
}
extern "C" int fn_802A0EB0(int a, int b, int c, int d, float f)
{
    E* e = fn_802A2830(fn_8028E860(a, b), a, 0, 0, 0, f, lbl_80384014[0], lbl_80384014[0], lbl_80384014[0]);
    int r;
    if (e) {
        unsigned short fl = e->fl;
        e->v20 = c;
        fl |= 1;
        e->v24 = d;
        e->fl = fl;
        r = e->v0;
    } else r = 0;
    return r;
}

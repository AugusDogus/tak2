#include "port/types.h"
#include "game/vtab.h"
struct V { F32 x, y, z; };
extern "C" {
extern F32 lbl_80383A78[];
int fn_80288D58(int a, int b, V* c, int d, float, float, float, float, int e, int f, int g);
}
extern "C" int WindGust__Spawn(int a, int b, int c, int d, float pf1, float pf2, float pf3, float pf4)
{
    PORT_TEMP0(V, v);
    V* p = &v;
    float k = lbl_80383A78[0];
    v.x = k;
    p->y = k;
    p->z = k;
    fn_80288D58(a, b, p, c, pf1, pf2, pf3, pf4, 0, d, 0);
}

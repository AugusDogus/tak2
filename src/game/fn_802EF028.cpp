#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct Ob { char pad[0x34]; V3 p; };
struct A { GP(Ob) o; S32 f4; };
extern "C" int fn_802EF028(int unused, A* a, V3* q, int unused2, int flag)
{
    if (flag == 1)
        return 0;
    int r = a->f4;
    if (r < 0) {
        V3 p = a->o->p;
        V3 d1;
        d1.x = q[0].x - p.x;
        d1.y = q[0].y - p.y;
        d1.z = q[0].z - p.z;
        V3 s1;
        s1.x = d1.x * d1.x;
        s1.y = d1.y * d1.y;
        s1.z = d1.z * d1.z;
        V3 d2;
        d2.x = q[1].x - p.x;
        d2.y = q[1].y - p.y;
        d2.z = q[1].z - p.z;
        V3 s2;
        s2.x = d2.x * d2.x;
        s2.y = d2.y * d2.y;
        s2.z = d2.z * d2.z;
        float a1 = s1.x + s1.y + s1.z;
        float a2 = s2.x + s2.y + s2.z;
        return a1 >= a2;
    }
    return r;
}

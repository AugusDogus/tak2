#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_CMPVALS=1
struct Ob { char pad[0x34]; Vec3f p; };
struct A { GP(Ob) o; S32 f4; };
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }
extern "C" int fn_802EF028(int unused, A* a, Vec3f* q, int unused2, int flag)
{
    if (flag == 1) return 0;
    if (a->f4 >= 0) return a->f4;
    Vec3f p = a->o->p;
    float d0 = LenSq(q[0] - p); float d1 = LenSq(q[1] - p); return d0 >= d1;
}

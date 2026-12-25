#include "port/types.h"
#include "math/vec.h"
struct Hit { char pad0[0x20]; F32 dist, m24; U8 kind; };
struct Coll {
    char pad0[0x24]; F32 length; char pad28[0x9c - 0x28]; F32 radius;
    char pada0[0x18c - 0xa0]; Vec3f half;
};
extern "C" int fn_800ECCD0(Coll*, float, float, float, float, Hit*);
extern "C" int fn_800ED060(Coll* p, Vec3f* a, F32* lo, F32* hi, float t, Hit* r)
{
    Vec3f& h = p->half;
    if (!fn_800ECCD0(p, -h.x, -h.z, h.z, t, r) && !fn_800ECCD0(p, a->x, a->z, h.z, t, r)) return 0;
    r->m24 = 0.0f;
    *lo = r->dist * p->length;
    *hi = *lo + p->radius;
    *lo = *lo - p->radius;
    r->kind = 5;
    return 1;
}
// ppcdiff-run: PPC_RET=fn_800ECCD0=0
// ppcdiff-run: PPC_RET=fn_800ECCD0=1

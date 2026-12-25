#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_ARGS=f1=1.0,f2=1.0
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=0.0
// ppcdiff-run: PPC_ARGS=f1=1e-30,f2=0.0
struct Vel : Vec3f { void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
struct Pl { char pad[0x3a4]; Vec3f v; };
struct P { GP(Pl) pl; char p4[0x28ac]; Vec3f v; };
extern "C" void fn_801333F8(P* p, Vel* o1, Vec3f* o2, float a, float b)
{
    float s = a + b;
    if (IsZero(s, 1.0f)) {
        *o2 = p->pl->v;
        o1->Zero();
    } else {
        s = 1.0f / s;
        o2->x = s * (b * p->pl->v.x + a * p->v.x);
        o2->z = s * (b * p->pl->v.z + a * p->v.z);
        o1->x = a * o2->x;
        o1->z = a * o2->z;
    }
}

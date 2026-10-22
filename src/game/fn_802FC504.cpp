#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
struct D { char pad[0x60]; Vec3f mn, mx; };
struct Mt { F32 m[16]; };
struct O { char pad[0x44]; GP(D) d; char pad2[4]; Mt mt; char pad3[0x400 - 0x8c]; S32 i400; };
extern "C" void fn_802FC62C(O*, Vec3f*, float);
extern "C" void fn_802FC504(O* o, Vec3f* p, float pf1) {
    if (o->i400) {
        D* d = o->d;
        int in = 0;
        float x = p->x;
        if (!(x < d->mn.x) && !(x > d->mx.x) && !(p->y < d->mn.y) && !(p->y > d->mx.y) && !(p->z < d->mn.z)) in = p->z <= d->mx.z;
        if (in) {
            Vec3f q(x * o->mt.m[0] + p->y * o->mt.m[4] + p->z * o->mt.m[8] + o->mt.m[12],
                    x * o->mt.m[1] + p->y * o->mt.m[5] + p->z * o->mt.m[9] + o->mt.m[13],
                    x * o->mt.m[2] + p->y * o->mt.m[6] + p->z * o->mt.m[10] + o->mt.m[14]);
            fn_802FC62C(o, &q, pf1);
        }
    }
}

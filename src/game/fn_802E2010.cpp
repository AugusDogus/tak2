#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "math/vec.h"
struct D { char pad[0x60]; Vec3f mn, mx; };
struct Mt { F32 m[16]; };
struct O { char pad[0x4c]; Mt mt; char pad3[0x8c - 0x8c]; };
struct O2 { char pad[0x4c]; Mt mt; char pad1[0x8c - 0x8c]; };
struct OO { char pad[0x4c]; Mt mt; GP(D) d; char pad2[0x374 - 0x90]; S32 i374; };
extern "C" void fn_80308400(OO*, Vec3f*, float);
extern "C" void fn_802E2010(OO* o, Vec3f* p, float pf1) {
    D* d = o->d;
    if (d && o->i374) {
        int in = 0;
        float x = p->x;
        if (!(x < d->mn.x) && !(x > d->mx.x) && !(p->y < d->mn.y) && !(p->y > d->mx.y) && !(p->z < d->mn.z)) in = p->z <= d->mx.z;
        if (in) {
            Vec3f q(x * o->mt.m[0] + p->y * o->mt.m[4] + p->z * o->mt.m[8] + o->mt.m[12],
                    x * o->mt.m[1] + p->y * o->mt.m[5] + p->z * o->mt.m[9] + o->mt.m[13],
                    x * o->mt.m[2] + p->y * o->mt.m[6] + p->z * o->mt.m[10] + o->mt.m[14]);
            fn_80308400(o, &q, pf1);
        }
    }
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "math/vec.h"
struct O {
    char pad[0xc];
    Vec3f mn, mx;
    char pad2[0x28 - 0x24];
    GP(Mtx33) m;
    GP(Vec3f) c;
};
extern "C" int fn_802C4390(O* o, Vec3f* p) {
    Vec3f d = *p - *o->c;
    Mtx33* M = o->m;
    Vec3f l(d.x * M->m[0] + d.y * M->m[1] + d.z * M->m[2],
            d.x * M->m[3] + d.y * M->m[4] + d.z * M->m[5],
            d.x * M->m[6] + d.y * M->m[7] + d.z * M->m[8]);
    int r = 0;
    if (!(l.x < o->mn.x) && !(l.x > o->mx.x) && !(l.y < o->mn.y) && !(l.y > o->mx.y) && !(l.z < o->mn.z)) r = l.z <= o->mx.z;
    return r;
}

#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct O { char pad[0x20]; GP(Mtx33) m; GP(Vec3f) t; };
extern "C" void fn_8024E710(int unused, int sel, O* o, Vec3f* a, Vec3f* in, Vec3f* res) {
    switch (sel) {
    case 0: a->x = -in->x; break;
    case 1: a->y = -in->y; break;
    case 2: a->z = -in->z; break;
    case 3: a->x = in->x; break;
    case 4: a->y = in->y; break;
    case 5: a->z = in->z; break;
    default: break;
    }
    Vec3f v = *a * *o->m;
    Vec3f r = v + *o->t;
    *res = r;
}

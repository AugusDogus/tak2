// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Point {
    S32 f0;
    GP(Vec3f) pos;
    GP(Mtx33) rot;
    S32 attached;
    Vec3f local;
};
extern "C" Vec3f fn_803088F8(char* self, Point* o)
{
    if (!o->attached) return *o->pos;
    const Vec3f& v = o->local;
    const Mtx33& M = *o->rot;
    const Vec3f& t = *o->pos;
    Vec3f r(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6] + t.x,
            v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7] + t.y,
            v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8] + t.z);
    return r;
}

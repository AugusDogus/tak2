#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "math/vec.h"
struct Rot : Mtx33 {};
static inline Vec3f Rows(const Vec3f& v, const Rot& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Bounds {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    bool Contains(const Vec3f& p) const
    {
        return !(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z;
    }
};
struct Box {
    S32 type;
    Bounds box;
    F32 radius;
    GP(Rot) rot;                         // +0x20
    GP(Vec3f) pos;                       // +0x24
    bool Contains(const Vec3f& p) const { return box.Contains(Rows(p - *pos, *rot).Ref()); }
};
struct Shape {
    char pad0[8];
    Box box;                             // +0x08
};
extern "C" int fn_802C4390(Shape* o, const Vec3f& p) { return o->box.Contains(p); }

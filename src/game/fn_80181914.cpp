// ppcdiff-run: --sane
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct Diag : Mtx33 {
    Diag(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
struct Rot : Mtx33 {
    Vec3f Col(int i) const { return Vec3f(m[i], m[i + 3], m[i + 6]); }
};
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
struct Rect { F32 x0, z0, x1, z1; };
struct Bounds {
    S32 kind;
    Rect rect;                           // +0x04
};
struct Box {
    char pad0[0x10];
    Vec3f half;                          // +0x10
    char pad1c[4];
    GP(Rot) rot;                         // +0x20
    GP(Vec3f) pos;                       // +0x24
    Vec3f Half() const { return half; }
    int GetBounds(Bounds* out) const
    {
        out->kind = 0;
        Rect& r = out->rect;
        float d = (Abs(rot->Col(0)) * Diag(Half())).Ref().Sum();
        r.x0 = pos->x - d;
        r.x1 = pos->x + d;
        d = (Abs(rot->Col(2)) * Diag(Half())).Ref().Sum();
        r.z0 = pos->z - d;
        r.z1 = pos->z + d;
        return 1;
    }
};
struct Shape {
    char pad0[0x5c];
    Box box;                             // +0x5c
};
// World x / z bounds of an oriented box (half extents, rotation and position by pointer). Returns 1.
extern "C" int fn_80181914(Shape* o, Bounds* out) { return o->box.GetBounds(out); }

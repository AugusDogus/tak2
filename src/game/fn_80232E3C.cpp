#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
static inline Vec3f MulCol(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline void CopySigns(Vec3f& p, const Vec3f& s)
{
    if (!(s.x >= 0.0f)) p.x = -p.x;
    if (!(s.y >= 0.0f)) p.y = -p.y;
    if (!(s.z >= 0.0f)) p.z = -p.z;
}
struct Sphere { S32 kind; Vec3f c; F32 r; };
struct Box {
    S32 kind;
    Vec3f lo;
    Vec3f ext;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    Vec3f ToLocal(const Vec3f& w) const { return MulCol(w - *pos, *rot); }
};
struct SphereBox {
    char pad[0x18];
    GP(Sphere) sphere;
    GP(Box) box;
    U32 flags;
    S32 f24;
    S32 hit;
    S32 inside;
    Vec3f point;
};
// Tests the sphere against the box once; point is the closest point of the box.
extern "C" int fn_80232E3C(SphereBox* o)
{
    if (!(o->flags & 2)) {
        o->flags |= 2;
        Box* b = o->box;
        Sphere* s = o->sphere;
        Vec3f l = b->ToLocal(s->c);
        o->inside = 0;
        Vec3f a = Abs(l);
        const Vec3f& e = b->ext;
        if (!(a.x <= e.x)) {
            if (!(a.y <= e.y)) {
                if (!(a.z <= e.z)) o->point = e;
                else o->point.Set(e.x, e.y, a.z);
            } else {
                if (!(a.z <= e.z)) o->point.Set(e.x, a.y, e.z);
                else o->point.Set(e.x, a.y, a.z);
            }
        } else {
            if (!(a.y <= e.y)) {
                if (!(a.z <= e.z)) o->point.Set(a.x, e.y, e.z);
                else o->point.Set(a.x, e.y, a.z);
            } else {
                if (!(a.z <= e.z)) o->point.Set(a.x, a.y, e.z);
                else {
                    o->point = a;
                    o->inside = 1;
                }
            }
        }
        o->hit = LenSq(a - o->point) <= o->sphere->r * o->sphere->r;
        if (o->hit) {
            CopySigns(o->point, l);
            o->point = o->point * *o->box->rot + *o->box->pos;
        }
    }
    return o->hit;
}

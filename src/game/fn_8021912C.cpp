#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "math/vec.h"
struct M33 {
    F32 m[3][3];
};
struct Box { S32 f0; Vec3f lo, hi; const Vec3f& Lo() const { return lo; } };
struct OBox { char p0[0x10]; Vec3f ext; char p1c[4]; GP(M33) rot; GP(Vec3f) center; };
struct BoxPair {
    char p0[0x18];
    GP(Box) box;
    GP(OBox) obox;
    U32 flags;
    S32 hit;
};
// Half size h plus the oriented box's reach (half sizes e) along one axis.
static inline float Reach(float h, const Vec3f& e, float a, float b, float c) { return h + e.x * a + e.y * b + e.z * c; }
// Separating axis test between an axis aligned and an oriented box, computed once and cached in the pair.
extern "C" int fn_8021912C(BoxPair* o)
{
    if (o->flags & 1) return o->hit;
    o->flags |= 1;
    o->hit = 0;
    const Box* box = o->box;
    Vec3f half = (box->hi - box->Lo()) * 0.5f;
    const OBox* b = o->obox;
    const M33& R = *b->rot;
    Vec3f t = *b->center - (box->hi + box->lo) * 0.5f;
    const Vec3f& a = half;
    const Vec3f& e = b->ext;
    M33 A;
    A.m[0][0] = __builtin_fabsf(R.m[0][0]);
    A.m[1][0] = __builtin_fabsf(R.m[1][0]);
    A.m[2][0] = __builtin_fabsf(R.m[2][0]);
    if (Reach(a.x, e, A.m[0][0], A.m[1][0], A.m[2][0]) < __builtin_fabsf(t.x)) return 0;
    A.m[0][1] = __builtin_fabsf(R.m[0][1]);
    A.m[1][1] = __builtin_fabsf(R.m[1][1]);
    A.m[2][1] = __builtin_fabsf(R.m[2][1]);
    if (Reach(a.y, e, A.m[0][1], A.m[1][1], A.m[2][1]) < __builtin_fabsf(t.y)) return 0;
    A.m[0][2] = __builtin_fabsf(R.m[0][2]);
    A.m[1][2] = __builtin_fabsf(R.m[1][2]);
    A.m[2][2] = __builtin_fabsf(R.m[2][2]);
    if (Reach(a.z, e, A.m[0][2], A.m[1][2], A.m[2][2]) < __builtin_fabsf(t.z)) return 0;
    if (half.x * A.m[0][0] + a.y * A.m[0][1] + a.z * A.m[0][2] + e.x < __builtin_fabsf(t.x * R.m[0][0] + t.y * R.m[0][1] + t.z * R.m[0][2])) return 0;
    if (half.x * A.m[1][0] + a.y * A.m[1][1] + a.z * A.m[1][2] + e.y < __builtin_fabsf(t.x * R.m[1][0] + t.y * R.m[1][1] + t.z * R.m[1][2])) return 0;
    if (half.x * A.m[2][0] + a.y * A.m[2][1] + a.z * A.m[2][2] + e.z < __builtin_fabsf(t.x * R.m[2][0] + t.y * R.m[2][1] + t.z * R.m[2][2])) return 0;
    if (a.y * A.m[0][2] + a.z * A.m[0][1] + e.y * A.m[2][0] + e.z * A.m[1][0] < __builtin_fabsf(t.z * R.m[0][1] - t.y * R.m[0][2])) return 0;
    if (a.y * A.m[1][2] + a.z * A.m[1][1] + e.x * A.m[2][0] + e.z * A.m[0][0] < __builtin_fabsf(t.z * R.m[1][1] - t.y * R.m[1][2])) return 0;
    if (a.y * A.m[2][2] + a.z * A.m[2][1] + e.x * A.m[1][0] + e.y * A.m[0][0] < __builtin_fabsf(t.z * R.m[2][1] - t.y * R.m[2][2])) return 0;
    if (half.x * A.m[0][2] + a.z * A.m[0][0] + e.y * A.m[2][1] + e.z * A.m[1][1] < __builtin_fabsf(t.x * R.m[0][2] - t.z * R.m[0][0])) return 0;
    if (half.x * A.m[1][2] + a.z * A.m[1][0] + e.x * A.m[2][1] + e.z * A.m[0][1] < __builtin_fabsf(t.x * R.m[1][2] - t.z * R.m[1][0])) return 0;
    if (half.x * A.m[2][2] + a.z * A.m[2][0] + e.x * A.m[1][1] + e.y * A.m[0][1] < __builtin_fabsf(t.x * R.m[2][2] - t.z * R.m[2][0])) return 0;
    if (half.x * A.m[0][1] + a.y * A.m[0][0] + e.y * A.m[2][2] + e.z * A.m[1][2] < __builtin_fabsf(t.y * R.m[0][0] - t.x * R.m[0][1])) return 0;
    if (half.x * A.m[1][1] + a.y * A.m[1][0] + e.x * A.m[2][2] + e.z * A.m[0][2] < __builtin_fabsf(t.y * R.m[1][0] - t.x * R.m[1][1])) return 0;
    if (half.x * A.m[2][1] + a.y * A.m[2][0] + e.x * A.m[1][2] + e.y * A.m[0][2] < __builtin_fabsf(t.y * R.m[2][0] - t.x * R.m[2][1])) return 0;
    o->hit = 1;
    return 1;
}

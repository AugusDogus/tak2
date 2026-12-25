#include "port/types.h"
#include "math/vec.h"
// 3x3 matrix, row vectors (v * M).
struct M33 {
    F32 m[9];
    M33() {}
    M33 operator*(const M33& r) const
    {
        M33 t;
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        return t;
    }
    void SetTranspose(const M33& r)
    {
        m[0] = r.m[0]; m[1] = r.m[3]; m[2] = r.m[6];
        m[3] = r.m[1]; m[4] = r.m[4]; m[5] = r.m[7];
        m[6] = r.m[2]; m[7] = r.m[5]; m[8] = r.m[8];
    }
};
static inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Material { char pad[0x18]; M33 inertia; M33 invInertia; };
struct Leaf {
    S32 out;
    GP(Material) mat;
    char pad08[0x18];
    Vec3f pos;
    M33 rot;
    Vec3f vel;
    Vec3f angular;                       // +0x5c angular momentum
    char pad68[0xb0 - 0x68];
    S32 asleep;
};
// Adds a change of spin as angular momentum: the inertia tensor is brought to world space first.
extern "C" void fn_802F5168(Leaf* o, const Vec3f* spin)
{
    M33 t;
    t.SetTranspose(o->rot);
    M33 world = t * o->mat->inertia * o->rot;
    o->angular += *spin * world;
    o->asleep = 0;
}

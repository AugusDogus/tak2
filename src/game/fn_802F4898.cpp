#include "port/types.h"
#include "math/vec.h"
// 3x3 matrix, row vectors (v * M). The body product uses Times(), which computes all nine before storing.
struct M33 {
    F32 m[9];
    M33() {}
    M33(float a, float b, float c, float d, float e, float f, float g, float h, float i)
    {
        m[0] = a; m[1] = b; m[2] = c;
        m[3] = d; m[4] = e; m[5] = f;
        m[6] = g; m[7] = h; m[8] = i;
    }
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
    M33 Times(const M33& r) const
    {
        M33 t(m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6],
        m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7],
        m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8],
        m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6],
        m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7],
        m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8],
        m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6],
        m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7],
        m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8]);
        return t;
    }
    M33 operator*(float s) const
    {
        M33 t;
        t.m[0] = m[0] * s; t.m[1] = m[1] * s; t.m[2] = m[2] * s;
        t.m[3] = m[3] * s; t.m[4] = m[4] * s; t.m[5] = m[5] * s;
        t.m[6] = m[6] * s; t.m[7] = m[7] * s; t.m[8] = m[8] * s;
        return t;
    }
    M33& operator+=(const M33& r)
    {
        m[0] += r.m[0]; m[1] += r.m[1]; m[2] += r.m[2];
        m[3] += r.m[3]; m[4] += r.m[4]; m[5] += r.m[5];
        m[6] += r.m[6]; m[7] += r.m[7]; m[8] += r.m[8];
        return *this;
    }
    void Set(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
    }
    void SetSkew(const Vec3f& w)
    {
        m[0] = 0.0f; m[1] = w.z; m[2] = -w.y;
        m[3] = -w.z; m[4] = 0.0f; m[5] = w.x;
        m[6] = w.y; m[7] = -w.x; m[8] = 0.0f;
    }
    M33 Transposed() const { return M33(m[0], m[3], m[6], m[1], m[4], m[7], m[2], m[5], m[8]); }
};
static inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Material { char pad[0x14]; F32 invMass; M33 inertia; M33 invInertia; };
struct Leaf {
    S32 out;
    GP(Material) mat;
    char pad08[0x18];
    Vec3f pos;
    M33 rot;
    Vec3f vel;
    Vec3f angular;                       // +0x5c angular momentum
    Vec3f force, torque;
    M33 worldInv;
    Vec3f spin;
    S32 asleep;
};
extern "C" void fn_8020CDD8(M33*);          // orthonormalizes
// One Euler step of the rigid body: position, orientation, momentum, world inverse inertia, spin.
extern "C" void fn_802F4898(Leaf* o, float dt)
{
    o->pos += o->vel * dt;
    M33 s;
    s.SetSkew(o->spin);
    o->rot += o->rot * s * dt;
    o->vel += o->force * (o->mat->invMass * dt);
    o->angular += o->torque * dt;
    fn_8020CDD8(&o->rot);
    M33 t = o->rot.Transposed();
    o->worldInv.Set((t * o->mat->invInertia).Times(o->rot));
    o->spin = o->angular * o->worldInv;
}

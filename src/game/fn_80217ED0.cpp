#include "port/types.h"
#include "math/vec.h"
extern "C" {
float fn_8018D424(float);
float fn_8018D25C(float);
}
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b) {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotX(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    // *this = *this * r
    void Mul(const M33& r) {
        PORT_TEMP0(M33, t);
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
};
inline Vec3f operator*(const Vec3f& v, const M33& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
struct Actor { char p0[0x34]; Vec3f pos; M33 rot; };
struct OrbitCamera {
    char p0[0x10];
    F32 pitch, yaw, dist;
    GP(Actor) target;
    char p1[0x2c - 0x20];
    Vec3f look;
};
extern "C" {
extern Vec3f lbl_803D6148;      // world up
void fn_8021428C(Vec3f*, Vec3f*, Vec3f*, void*);
}
static inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
extern "C" void fn_80217ED0(OrbitCamera* o, void* out)
{
    if (o->target) o->look = o->target->pos;
    M33 a;
    M33& m = a;
    m.SetIdentity();
    {
        M33 b;
        M33& r = b;
        r.SetRotX(o->pitch);
        m.Mul(r);
        r.SetRotY(o->yaw);
        m.Mul(r);
    }
    Vec3f v(0.0f, 0.5f, 1.0f);
    NormFast(v);
    v.z *= o->dist;
    if (o->target) {
        v = v * m;
        v = v * o->target->rot;
        v += o->look;
    } else {
        v = v * m + o->look;
    }
    fn_8021428C(&v, &o->look, &lbl_803D6148, out);
}

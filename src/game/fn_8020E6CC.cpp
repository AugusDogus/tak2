#include "port/types.h"
#include "math/vec.h"
// out a2=16
static inline float Det2(float a, float b, float c, float d) { return a * d - c * b; }
static inline float Det3(float m0, float m1, float m2, float m3, float m4, float m5, float m6, float m7, float m8)
{
    return m0 * Det2(m4, m5, m7, m8) - m1 * Det2(m3, m5, m6, m8) + m2 * Det2(m3, m4, m6, m7);
}
// The adjoint is written column by column and scaled afterwards: the dead first stores keep the loads of m apart.
struct M33 {
    F32 m[9];
    void Set(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
        m[0] = a; m[1] = b; m[2] = c; m[3] = d; m[4] = e; m[5] = f; m[6] = g; m[7] = h; m[8] = i;
    }
    void Scale(float k) { m[0] *= k; m[1] *= k; m[2] *= k; m[3] *= k; m[4] *= k; m[5] *= k; m[6] *= k; m[7] *= k; m[8] *= k; }
    float Det() const { return Det3(m[0], m[1], m[2], m[3], m[4], m[5], m[6], m[7], m[8]); }
    void Adjoint(M33& o) const {
        o.m[0] = Det2(m[4], m[5], m[7], m[8]);
        o.m[3] = -Det2(m[3], m[5], m[6], m[8]);
        o.m[6] = Det2(m[3], m[4], m[6], m[7]);
        o.m[1] = -Det2(m[1], m[2], m[7], m[8]);
        o.m[4] = Det2(m[0], m[2], m[6], m[8]);
        o.m[7] = -Det2(m[0], m[1], m[6], m[7]);
        o.m[2] = Det2(m[1], m[2], m[4], m[5]);
        o.m[5] = -Det2(m[0], m[2], m[3], m[5]);
        o.m[8] = Det2(m[0], m[1], m[3], m[4]);
    }
};
struct M44 {
    F32 m[16];
    void Set(const M33& r, const Vec3f& t) {
        m[0] = r.m[0]; m[1] = r.m[1]; m[2] = r.m[2]; m[3] = 0.0f;
        m[4] = r.m[3]; m[5] = r.m[4]; m[6] = r.m[5]; m[7] = 0.0f;
        m[8] = r.m[6]; m[9] = r.m[7]; m[10] = r.m[8]; m[11] = 0.0f;
        m[12] = t.x; m[13] = t.y; m[14] = t.z; m[15] = 1.0f;
    }
};
// Inverse of an affine 4x4 matrix; returns 0 (d untouched) when it is singular.
extern "C" int fn_8020E6CC(const M44* s, M44* d)
{
    M33 p;
    p.Set(s->m[0], s->m[1], s->m[2], s->m[4], s->m[5], s->m[6], s->m[8], s->m[9], s->m[10]);
    float det = p.Det();
    if (IsZero(det, 1.0f)) return 0;
    M33 inv;
    p.Adjoint(inv); det = 1.0f / det; inv.Scale(det);
    Vec3f t;
    t.Set(-det * Det3(s->m[4], s->m[5], s->m[6], s->m[8], s->m[9], s->m[10], s->m[12], s->m[13], s->m[14]),
    det * Det3(s->m[0], s->m[1], s->m[2], s->m[8], s->m[9], s->m[10], s->m[12], s->m[13], s->m[14]),
    -det * Det3(s->m[0], s->m[1], s->m[2], s->m[4], s->m[5], s->m[6], s->m[12], s->m[13], s->m[14]));
    d->Set(inv, t);
    return 1;
}

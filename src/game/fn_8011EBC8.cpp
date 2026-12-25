#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F70; // pi/2
extern const F32 lbl_80406F74; // pi/4
// linear solve (LU with pivoting), result left in b
int fn_801B7434(F32* a, F32* b, S32* perm, F32* vv, int n, float tiny);
}
struct State {
    char p0[0x140]; F32 f140, f144;
    F32 a0, a1, a2; // 148
    F32 b0, b1, b2, b3; // 154
    F32 oa0, oa1, oa2; // 164
    F32 ob0, ob1, ob2, ob3; // 170
    F32 q1, q2, q0; // 180
    F32 k; // 18c
    F32 c[4]; // 190
    F32 f1a0;
};
// Same curve validation as fn_8017B8B4 (fan updraft flight) for another flight state (fields 0x10 lower, no +0x13c default): validate the
// two user-set response curves and, when they are well formed, fit and latch their
// polynomial coefficients. Curve 1 (+0x148.., angle c up to pi/2): a quadratic pair at +0x180. Curve 2 (+0x154..): a
// cubic through three conditions solved as a 4x4 system, coefficients at +0x190. Rejected input reverts to the last
// accepted values (+0x164.., +0x170..).
extern "C" void fn_8011EBC8(State* o)
{
    if (o->a0 < 0.0f) o->a0 = 0.0f;
    if (o->a1 > 0.0f) o->a1 = 0.0f;
    if (o->a2 < 0.0f) o->a2 = 0.0f;
    if (o->a2 > lbl_80406F70) o->a2 = lbl_80406F70;
    {
        float c = o->a2, T = lbl_80406F70, T2 = T * T, T3 = T2 * T;
        float den = T2 * c * c * (c - T);
        float m = (o->a0 - o->a1) * c * c; float q1 = m - T2 * o->a0; float q2 = T3 * o->a0 - m * c;
        if (!IsZero(den, q1) && !IsZero(den, q2)) {
            q1 /= den; q2 /= den;
            if (q2 <= 0.0f && q2 <= -3.0f * lbl_80406F74 * q1) {
                o->q1 = q1;
                o->q2 = q2;
                o->q0 = o->a0;
                o->oa0 = o->a0;
                o->oa1 = o->a1;
                o->oa2 = o->a2;
            }
        }
    }
    o->a0 = o->oa0;
    o->a1 = o->oa1;
    o->a2 = o->oa2;
    if (o->b0 < 0.0f) o->b0 = 0.0f;
    if (o->b0 > lbl_80406F70) o->b0 = lbl_80406F70;
    if (o->b1 < 0.0f) o->b1 = 0.0f;
    if (o->b2 < 0.0f) o->b2 = 0.0f;
    if (o->b2 > lbl_80406F70) o->b2 = lbl_80406F70;
    if (o->b3 < 0.0f) o->b3 = 0.0f;
    float k = o->b0 * o->b0;
    if (!IsZero(k, o->b1)) {
        F32 A[4][4], rhs[4], vv[4];
        S32 perm[4];
        float s = o->b0, u = o->b2, T = lbl_80406F70;
        k = o->b1 / k;
        A[0][3] = 1.0f; A[0][2] = s; A[0][1] = s * s; A[0][0] = s * s * s;
        A[1][3] = 1.0f; A[1][2] = u; A[1][1] = u * u; A[1][0] = u * u * u;
        A[2][3] = 1.0f; A[2][2] = T; A[2][1] = T * T; A[2][0] = T * T * T;
        A[3][3] = 0.0f; A[3][2] = 1.0f; A[3][1] = 2.0f * u; A[3][0] = 3.0f * u * u;
        rhs[0] = o->b1; rhs[1] = o->b3; rhs[2] = 0.0f; rhs[3] = 0.0f;
        if (fn_801B7434(A[0], rhs, perm, vv, 4, 0.0001f)) {
            float s1 = o->b0;
            float ds = (3.0f * rhs[0] * s1 + 2.0f * rhs[1]) * s1 + rhs[2];
            float dT = (3.0f * rhs[0] * T + 2.0f * rhs[1]) * T + rhs[2];
            if (ds >= 2.0f * k * s1 && dT <= 0.0f) {
                o->k = k;
                o->c[0] = rhs[0];
                o->c[1] = rhs[1];
                o->c[2] = rhs[2];
                o->c[3] = rhs[3];
                o->ob0 = o->b0;
                o->ob1 = o->b1;
                o->ob2 = o->b2;
                o->ob3 = o->b3;
            }
        }
    }
    o->b0 = o->ob0;
    o->b1 = o->ob1;
    o->b2 = o->ob2;
    o->b3 = o->ob3;
    o->f1a0 = -o->f140 / o->f144;
}

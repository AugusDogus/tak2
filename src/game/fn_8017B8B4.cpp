#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80406F70;           // pi/2
extern const F32 lbl_80406F74;           // pi/4
// linear solve (LU with pivoting), result left in b
int fn_801B7434(F32* a, F32* b, S32* perm, F32* vv, int n, float tiny);
}
struct State {
    char pad0[0x13c];
    F32 maxTurnRate;                     // +0x13c
    char pad140[0x150 - 0x140];
    F32 bottomSpeed, cushion;            // +0x150
    F32 maxAscent, maxDescent, neutralPitch;                       // +0x158
    F32 breakPitch, breakSpeed, peakPitch, peakSpeed;              // +0x164
    F32 okAscent, okDescent, okNeutral;                            // +0x174 last accepted values
    F32 okBreakPitch, okBreakSpeed, okPeakPitch, okPeakSpeed;      // +0x180
    F32 v3, v2, v0;                      // +0x190
    F32 h2;                              // +0x19c
    F32 c3, c2, c1, c0;                  // +0x1a0
    F32 slope;                           // +0x1b0
};
static inline float Mul(float a, float b) { return a * b; }
// Fan updraft flight state (variables registered by fn_8017B578): validate its two tunable response curves and, when
// they are well formed, fit and latch their polynomial coefficients. Curve 1 (+0x158 FanUpdraftMaxAscent, +0x15c
// MaxDescent, +0x160 NeutralPitch, an angle up to pi/2): a quadratic pair at +0x190. Curve 2 (+0x164 BreakpointHorizPitch,
// +0x168 BreakpointHorizSpeed, +0x16c PeakHorizPitch, +0x170 PeakHorizSpeed): a
// cubic through three conditions solved as a 4x4 system, coefficients at +0x1a0. Rejected input reverts to the last
// accepted values (+0x174.., +0x180..).
extern "C" void fn_8017B8B4(State* s)
{
    s->maxTurnRate = 6.0f;
    if (!(s->maxAscent >= 0.0f)) s->maxAscent = 0.0f;
    if (!(s->maxDescent <= 0.0f)) s->maxDescent = 0.0f;
    if (!(s->neutralPitch >= 0.0f)) s->neutralPitch = 0.0f;
    if (!(s->neutralPitch <= lbl_80406F70)) s->neutralPitch = lbl_80406F70;
    {
        float t = lbl_80406F70;
        float c = s->neutralPitch, a = s->maxAscent, b = s->maxDescent;
        float den = t * t * c * c * (c - t);
        float n1 = (a - b) * c * c - t * t * a;
        float n2 = t * t * t * a - (a - b) * c * c * c;
        if (!IsZero(den, n1) && !IsZero(den, n2)) {
            n2 /= den;
            n1 /= den;
            if (!(n2 > 0.0f) && !(n2 > lbl_80406F74 * Mul(n1, -3.0f))) {
                s->v3 = n1;
                s->v2 = n2;
                s->v0 = s->maxAscent;
                s->okAscent = s->maxAscent;
                s->okDescent = s->maxDescent;
                s->okNeutral = s->neutralPitch;
            }
        }
    }
    s->maxAscent = s->okAscent;
    s->maxDescent = s->okDescent;
    s->neutralPitch = s->okNeutral;
    if (!(s->breakPitch >= 0.0f)) s->breakPitch = 0.0f;
    if (!(s->breakPitch <= lbl_80406F70)) s->breakPitch = lbl_80406F70;
    if (!(s->breakSpeed >= 0.0f)) s->breakSpeed = 0.0f;
    if (!(s->peakPitch >= 0.0f)) s->peakPitch = 0.0f;
    if (!(s->peakPitch <= lbl_80406F70)) s->peakPitch = lbl_80406F70;
    if (!(s->peakSpeed >= 0.0f)) s->peakSpeed = 0.0f;
    float k = s->breakPitch * s->breakPitch;
    if (!IsZero(k, s->breakSpeed)) {
        PORT_TEMP0(F32, A[16]);
        PORT_TEMP0(F32, rhs[4]);
        PORT_TEMP0(F32, vv[4]);
        PORT_TEMP0(S32, perm[4]);
        float x = s->breakPitch, u = s->peakPitch, t = lbl_80406F70;
        k = s->breakSpeed / k;
        A[3] = 1.0f; A[2] = x; A[1] = x * x; A[0] = x * x * x;
        A[7] = 1.0f; A[6] = u; A[5] = u * u; A[4] = u * u * u;
        A[11] = 1.0f; A[10] = t; A[9] = t * t; A[8] = t * t * t;
        A[15] = 0.0f; A[14] = 1.0f; A[13] = u + u; A[12] = 3.0f * u * u;
        rhs[0] = s->breakSpeed; rhs[1] = s->peakSpeed; rhs[2] = 0.0f; rhs[3] = 0.0f;
        if (fn_801B7434(A, rhs, perm, vv, 4, 0.0001f)) {
            float x = s->breakPitch;
            float ds = (rhs[0] * Mul(x, 3.0f) + (rhs[1] + rhs[1])) * x + rhs[2];
            float dt = (rhs[0] * Mul(t, 3.0f) + (rhs[1] + rhs[1])) * t + rhs[2];
            if (!(ds < (k + k) * x) && !(dt > 0.0f)) {
                s->h2 = k;
                s->c3 = rhs[0];
                s->c2 = rhs[1];
                s->c1 = rhs[2];
                s->c0 = rhs[3];
                s->okBreakPitch = s->breakPitch;
                s->okBreakSpeed = s->breakSpeed;
                s->okPeakPitch = s->peakPitch;
                s->okPeakSpeed = s->peakSpeed;
            }
        }
    }
    s->breakPitch = s->okBreakPitch;
    s->breakSpeed = s->okBreakSpeed;
    s->peakPitch = s->okPeakPitch;
    s->peakSpeed = s->okPeakSpeed;
    s->slope = -s->bottomSpeed / s->cushion;
}

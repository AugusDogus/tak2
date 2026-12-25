// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_RET=fn_801B6420=0
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0 PPC_RET=fn_801B6420=1
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=0
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=1
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=3
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=4
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x41000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000 PPC_RET=fn_801B6420=2
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x3f800000,a1+0x464=0x40800000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000 PPC_RET=fn_801B6420=2
// ppcdiff-plain: off the stubbed solver returns a random root count
#include "port/types.h"
struct Cfg { F32 f0, f4, rest, fc, f10, f14, f18, f1c, f20, f24, f28; };
struct Sprung {
    char p0[0x40c];
    GP(Cfg) cfg;
    char p410[0x45c - 0x410];
    F32 speed, x, v;
    char p468[0x4a8 - 0x468];
    S32 mode;
    F32 reach2, v0, t0, a0, b0;
    char p4c0[0x4f4 - 0x4c0];
    F32 lastX, lastV;
};
extern "C" {
void fn_800A8964(Sprung*, F32*, F32*, F32*, float, float, float, float);
int fn_801B6420(int n, F32* a, F32* out, F32* b, float p, float q, int maxit, float tolp, float tolq);   // polynomial roots
}
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Sets up the swing of a rope-like link (s) from its speed (+0x45c) and offset (+0x460, +0x464; copied to +0x4f4,
// +0x4f8) against the anchor data (+0x40c): no speed -> mode 2 with reach 0; reach^2 = (speed * +0x28)^2 in +0x4ac;
// on the reach circle -> mode 1, outside it -> mode 2. Inside (mode 0) the release time is the largest root of a
// quartic (solver fn_801B6420, 100 iterations, tolerance 0.005; 0 without roots) and fn_800A8964 derives the
// swing parameters +0x4b4 / +0x4b8 / +0x4bc from it.
extern "C" void fn_800A8A48(Sprung* s)
{
    float a = s->speed, b = s->x, c = s->v;
    s->lastX = b;
    s->lastV = c;
    if (!(Fabs(a) >= 1e-7f)) {
        s->mode = 2;
        s->reach2 = 0.0f;
        return;
    }
    float t = a * s->cfg->f28;
    s->reach2 = t * t;
    float dy = b - s->cfg->rest;
    float u = s->cfg->f10 * dy;
    float q = u * u;
    float sum = c * c + q;
    if (!(Fabs(sum - s->reach2) >= 1e-7f)) {
        s->mode = 1;
        return;
    }
    if (!(sum <= s->reach2)) {
        s->mode = 2;
        return;
    }
    s->mode = 0;
    s->v0 = a * s->cfg->f24;
    float g = s->cfg->f20 * dy;
    F32 coef[5];
    F32 roots[4];
    F32 tmp[10];
    float h = c + g;
    float w = g * s->v0;
    coef[4] = 1.0f;
    coef[3] = 0.0f;
    coef[2] = -q - h * h;
    coef[1] = 2.0f * w * h;
    coef[0] = -w * w;
    int n = fn_801B6420(4, coef, roots, tmp, 0.0f, 0.0f, 100, 0.005f, 0.005f);
    if (n == 0) {
        roots[0] = 0.0f;
        n = 1;
    }
    float best = roots[0];
    for (int k = 1; k < n; k++) {
        if (!(roots[k] <= best)) best = roots[k];
    }
    fn_800A8964(s, &s->t0, &s->a0, &s->b0, best, u, h, w);
}

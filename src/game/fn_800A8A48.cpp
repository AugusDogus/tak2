// ppcdiff-run: --sane PPC_CMPVALS=1 PPC_RET=fn_801B6420=0
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0 PPC_RET=fn_801B6420=1
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=0
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=1
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=3
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x3f000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000,0x92000020=0x3f000000,0x92000024=0x3f800000 PPC_RET=fn_801B6420=4
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x40000000,a1+0x464=0x41000000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000 PPC_RET=fn_801B6420=2
// ppcdiff-run: --sane PPC_POKE=a1+0x45c=0x3f800000,a1+0x460=0x3f800000,a1+0x464=0x40800000,a1+0x40c=0x92000000,0x92000028=0x40800000,0x92000008=0x3f800000,0x92000010=0x3f800000 PPC_RET=fn_801B6420=2
// ppcdiff-plain: off the stubbed solver returns a random root count
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_800A8964(char*, F32*, F32*, F32*, float, float, float, float);
int fn_801B6420(int n, F32* a, F32* out, F32* b, int maxit, float p, float q, float tolp, float tolq);   // in a2=5 out a3=4 a4=4   polynomial roots
}
static inline float Fabs(float x) { return __builtin_fabs(x); }
// Sets up the swing of a rope-like link (s) from its speed (+0x45c) and offset (+0x460, +0x464; copied to +0x4f4,
// +0x4f8) against the anchor data (+0x40c): no speed -> mode 2 with reach 0; reach^2 = (speed * +0x28)^2 in +0x4ac;
// on the reach circle -> mode 1, outside it -> mode 2. Inside (mode 0) the release time is the largest root of a
// quartic (solver fn_801B6420, 100 iterations, tolerance 0.005; 0 without roots) and fn_800A8964 derives the
// swing parameters +0x4b4 / +0x4b8 / +0x4bc from it.
extern "C" void fn_800A8A48(char* s)
{
    float a = F(F32, s, 0x45c), b = F(F32, s, 0x460), c = F(F32, s, 0x464);
    F(F32, s, 0x4f4) = b;
    F(F32, s, 0x4f8) = c;
    if (!OGe(Fabs(a), 1e-7f)) {
        F(S32, s, 0x4a8) = 2;
        F(F32, s, 0x4ac) = 0.0f;
        return;
    }
    char* m = F(GP(char), s, 0x40c);
    float t = a * F(F32, m, 0x28);
    float r2 = t * t;
    F(F32, s, 0x4ac) = r2;
    float dy = b - F(F32, m, 8);
    float u = F(F32, m, 0x10) * dy;
    float q = u * u;
    float sum = c * c + q;
    if (!OGe(Fabs(sum - r2), 1e-7f)) {
        F(S32, s, 0x4a8) = 1;
        return;
    }
    if (!OLe(sum, r2)) {
        F(S32, s, 0x4a8) = 2;
        return;
    }
    F(S32, s, 0x4a8) = 0;
    float v = a * F(F32, m, 0x24);
    F(F32, s, 0x4b0) = v;
    float g = F(F32, m, 0x20) * dy;
    float w = g * v;
    float h = c + g;
    F32 coef[5];
    F32 roots[4];
    F32 tmp[4];
    coef[4] = 1.0f;
    coef[3] = 0.0f;
    coef[2] = -q - h * h;
    coef[1] = (w + w) * h;
    coef[0] = -w * w;
    int n = fn_801B6420(4, coef, roots, tmp, 100, 0.0f, 0.0f, 0.005f, 0.005f);
    if (n == 0) {
        roots[0] = 0.0f;
        n = 1;
    }
    float best = roots[0];
    for (int k = 1; k < n; k++) {
        if (!OLe(roots[k], best)) best = roots[k];
    }
    fn_800A8964(s, (F32*)(s + 0x4b4), (F32*)(s + 0x4b8), (F32*)(s + 0x4bc), best, u, h, w);
}

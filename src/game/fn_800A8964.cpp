#include "port/types.h"
struct Cfg { F32 f0, f4, f8, fc, stiffness; };
struct Sprung {
    char p0[0x40c];
    GP(Cfg) cfg;
    char p410[0x4b0 - 0x410];
    F32 f4b0;
};
// True if f is zero/denormal, or negligible relative to ref (compares float exponents).
static inline bool IsZero(float f, float ref)
{
    unsigned e = (*(unsigned*)&f >> 23) & 0xff;
    if (e != 0) return ((*(unsigned*)&ref >> 23) & 0xff) >= e + 127;
    return true;
}
extern "C" void fn_800A8964(Sprung* p, F32* o1, F32* o2, F32* o3, float a, float b, float c, float d)
{
    *o1 = (a - p->f4b0) / p->cfg->stiffness;
    if (IsZero(a, b)) {
        *o2 = 0.0f;
        *o3 = 1.0f;
    } else {
        *o2 = b / a;
        *o3 = d - c * a;
        float a2 = a * a;
        if (IsZero(a2, *o3)) {
            *o2 = 0.0f;
            *o3 = 1.0f;
        } else *o3 /= a2;
    }
}
// ppcdiff-run: PPC_ARGS=f1=2.0,f2=1.0,f3=1.0,f4=1.0
// ppcdiff-run: PPC_ARGS=f1=0.0,f2=1.0
// ppcdiff-run: PPC_ARGS=f1=1e-30,f2=1e30
// ppcdiff-run: PPC_ARGS=f1=1e-20,f2=1.0,f3=0.0,f4=1e20

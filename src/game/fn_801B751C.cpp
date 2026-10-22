#include "port/types.h"
#include "game/vtab.h"
struct F1 { VS1(a) virtual int Eval(float x, F32* y); };
extern "C" { extern F32 lbl_80379B64[]; extern F32 lbl_80379B68[]; }
// Secant iteration on s->Eval, updating *xp from the step x0; returns 1 on convergence.
extern "C" int fn_801B751C(F1* s, F32* xp, float x0, float tol, int maxit) {
    float y0;
    float y1;
    if (!s->Eval(*xp - x0, &y0)) return 0;
    for (int i = 0; i < maxit; i++) {
        if (!s->Eval(*xp, &y1)) return 0;
        float e = __builtin_fabsf(x0 * y1) * lbl_80379B64[0];
        if (!(y0 < y1 - e)) {
            if (!(y0 > y1 + e)) return 0;
        }
        x0 = x0 * (y1 / (y0 - y1));
        *xp = *xp + x0;
        if (__builtin_fabsf(*xp) > lbl_80379B68[0]) {
            if (__builtin_fabsf(x0 / *xp) < tol) return 1;
        } else {
            if (__builtin_fabsf(x0) < tol) return 1;
        }
        y0 = y1;
    }
    return 0;
}

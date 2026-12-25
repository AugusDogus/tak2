#include "port/types.h"
extern "C" { int fn_801B5FC4(int, F32*, F32*, F32*, int, float, float, float, float); int fn_801B6330(float, float, F32*, F32*, int); }
extern "C" int fn_801B6420(int n, F32* a, F32* out, F32* b, float p, float q, int maxit, float tolp, float tolq) {
    int deg = fn_801B5FC4(n, a, out, b, maxit, p, q, tolp, tolq);
    if (deg < 0) return deg;
    int k = 0;
    int i = 0;
    if (i < deg) {
        F32* d2 = out + 1;
        F32* d1 = out;
        for (; i < deg; i += 2) {
            if (fn_801B6330(out[0], out[1], d1, d2, 0)) { d2 += 2; d1 += 2; k += 2; }
            out += 2;
        }
    }
    if (deg & 1) return k - 1;
    return k;
}

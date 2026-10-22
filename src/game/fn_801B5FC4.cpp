#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=4,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x41c00000,0x92000004=0xc2480000,0x92000008=0x420c0000,0x9200000c=0xc1200000,0x92000010=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0xc0c00000,0x92000004=0x41300000,0x92000008=0xc0c00000,0x9200000c=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=2,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x40000000,0x92000004=0xc0400000,0x92000008=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=1,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x40400000,0x92000004=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=4,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x40000000,0x9200000c=0xc0400000,0x92000010=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=5,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x41c00000,0x92000004=0xc2480000,0x92000008=0x420c0000,0x9200000c=0xc1200000,0x92000010=0x3f800000,0x92000014=0x00000000
// ppcdiff-run: PPC_ARGS=a1=2,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x00000000,0x92000004=0x00000000,0x92000008=0x00000000
// ppcdiff-run: PPC_ARGS=a1=3,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x40c00000,0x92000004=0xc0a00000,0x92000008=0x3f800000,0x9200000c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=4,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=1,f1=0.5,f2=0.5,f3=0.0001,f4=0.0001 PPC_POKE=0x92000000=0x41c00000,0x92000004=0xc2480000,0x92000008=0x420c0000,0x9200000c=0xc1200000,0x92000010=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0,a2=0x92000000,a3=0x92100000,a4=0x92200000,a5=50
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// Bairstow root finder. a[0..n] polynomial coefficients (low order first, destroyed), b scratch
// (needs 2*(n+1) floats). Roots are written to out as pairs: a quadratic factor gives (p, q) for
// x^2 - p x - q, a linear root gives (r, 0). Returns the effective degree, -1 if no convergence,
// -2 if the polynomial is empty.
static inline float Fabs(float x) { return x < 0.0f ? -x : x; }
extern "C" int fn_801B5FC4(int n, F32* a, F32* out, F32* b, int maxit, float p, float q, float tolp, float tolq) {
    const float tiny = 1.000000013351432e-10f;
    if (n <= 0) return -2;
    while (n > 0 && !(Fabs(a[n]) > tiny)) n--;
    if (n <= 0) return -2;
    int deg = n;
    int zeros = 0;
    while (!(Fabs(a[0]) > tiny)) {
        zeros++;
        for (int i = 0; i < n; i++) a[i] = a[i + 1];
        n--;
    }
    F32* c = b + n + 1;
    int idx = 0;
    while (n > 2) {
        int it;
        for (it = 0; it < maxit; it++) {
            b[n] = a[n];
            b[n - 1] = a[n - 1] + p * b[n];
            c[n] = b[n];
            c[n - 1] = b[n - 1] + p * c[n];
            for (int k = n - 2; k >= 0; k--) {
                b[k] = a[k] + p * b[k + 1] + q * b[k + 2];
                c[k] = b[k] + p * c[k + 1] + q * c[k + 2];
            }
            float det = c[2] * c[2] - c[3] * c[1];
            if (!(Fabs(det) > tiny)) {
                p += 1.0f; q += 1.0f;
                it = -1;
                continue;
            }
            float dp = (b[0] * c[3] - b[1] * c[2]) / det;
            float dq = (b[1] * c[1] - b[0] * c[2]) / det;
            p += dp; q += dq;
            float rp = Fabs(p) > 1.0f ? Fabs(dp / p) : Fabs(dp);
            if (!(rp < tolp)) continue;
            float rq = Fabs(q) > 1.0f ? Fabs(dq / q) : Fabs(dq);
            if (rq < tolq) break;
        }
        if (it >= maxit) return -1;
        out[idx++] = p;
        out[idx++] = q;
        n -= 2;
        for (int i = 0; i <= n; i++) a[i] = b[i + 2];
    }
    if (n == 1) {
        out[idx++] = -a[0] / a[1];
        out[idx++] = 0.0f;
        zeros--;
    } else if (n == 2) {
        out[idx++] = -a[1] / a[2];
        out[idx++] = -a[0] / a[2];
    }
    for (; zeros > 0; zeros -= 2) { out[idx++] = 0.0f; out[idx++] = 0.0f; }
    return deg;
}

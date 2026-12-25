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
extern "C" int fn_801B5FC4(int n, F32* a, F32* out, F32* b, int maxit, float p, float q, float tolp, float tolq) {
    int i;
    while (n > 0 && __builtin_fabsf(a[n]) <= 1.0e-10f) n--;
    if (n <= 0) return -2;
    int m = n;
    int zeros = 0;
    while (__builtin_fabsf(a[0]) <= 1.0e-10f) {
        zeros++;
        for (i = 0; i < m; i++) a[i] = a[i + 1];
        m--;
    }
    F32* c = b + m + 1;
    int idx = 0;
    while (m > 2) {
        int it;
        for (it = 0; it < maxit; it++) {
            b[m] = a[m];
            i = m - 1;
            b[i] = a[i] + p * b[m];
            c[m] = b[m];
            c[i] = b[i] + p * c[m];
            for (i--; i >= 0; i--) {
                b[i] = a[i] + p * b[i + 1] + q * b[i + 2];
                c[i] = b[i] + p * c[i + 1] + q * c[i + 2];
            }
            float det = c[2] * c[2] - c[3] * c[1];
            if (!(__builtin_fabsf(det) <= 1.0e-10f)) {
                float dp = (b[0] * c[3] - b[1] * c[2]) / det;
                float dq = (b[1] * c[1] - b[0] * c[2]) / det;
                p += dp;
                q += dq;
                float e;
                if (!(__builtin_fabsf(p) <= 1.0f)) e = __builtin_fabsf(dp / p);
                else e = __builtin_fabsf(dp);
                if (!(e >= tolp)) {
                    if (!(__builtin_fabsf(q) <= 1.0f)) e = __builtin_fabsf(dq / q);
                    else e = __builtin_fabsf(dq);
                    if (e < tolq) break;
                }
            } else {
                p += 1.0f;
                q += 1.0f;
                it = -1;
            }
        }
        if (it >= maxit) return -1;
        out[idx++] = p;
        out[idx++] = q;
        m -= 2;
        for (i = 0; i <= m; i++) a[i] = b[i + 2];
    }
    switch (m) {
    case 1:
        out[idx++] = -a[0] / a[1];
        out[idx++] = 0.0f;
        zeros--;
        break;
    case 2:
        out[idx++] = -a[1] / a[2];
        out[idx++] = -a[0] / a[2];
        break;
    }
    while (zeros > 0) {
        out[idx++] = 0.0f;
        out[idx++] = 0.0f;
        zeros -= 2;
    }
    return n;
}

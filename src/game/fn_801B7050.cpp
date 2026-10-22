#include "port/types.h"
// LU decomposition with scaled partial pivoting. a is n x n row-major (rows addressed through
// perm), vv receives the row maxima, *sign counts the row swaps. Returns 0 if singular.
extern "C" int fn_801B7050(F32* a, S32* perm, S32* sign, F32* vv, int n, float tiny) {
    int i, k;
    for (i = 0; i < n; i++) {
        perm[i] = i;
        vv[i] = __builtin_fabsf(a[i * n]);
        for (int j = i * n + 1; j < i * n + n; j++) {
            float t = __builtin_fabsf(a[j]);
            if (t > vv[i]) vv[i] = t;
        }
    }
    *sign = 0;
    for (k = 0; k < n - 1; k++) {
        int pk = perm[k];
        float best = __builtin_fabsf(a[pk * n + k] / vv[pk]);
        int imax = k;
        for (int j = k + 1; j < n; j++) {
            int pj = perm[j];
            float t = __builtin_fabsf(a[pj * n + k] / vv[pj]);
            if (t > best) { best = t; imax = j; }
        }
        if (!(best >= tiny)) return 0;
        if (imax != k) {
            int tmp = perm[k];
            perm[k] = perm[imax];
            perm[imax] = tmp;
            pk = perm[k];
            (*sign)++;
        }
        for (int j = k + 1; j < n; j++) {
            int pj = perm[j];
            float f = a[pj * n + k] / a[pk * n + k];
            a[pj * n + k] = f;
            for (int m = k + 1; m < n; m++) a[pj * n + m] = a[pj * n + m] - f * a[pk * n + m];
        }
    }
    int pn = perm[n - 1];
    return !(__builtin_fabsf(a[pn * n + k] / vv[pn]) < tiny);
}

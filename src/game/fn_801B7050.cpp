#include "port/types.h"
// LU decomposition with scaled partial pivoting. a is n x n row-major (rows addressed through
// perm), vv receives the row maxima, *sign counts the row swaps. Returns 0 if singular.
extern "C" int fn_801B7050(F32* a, S32* perm, S32* sign, F32* vv, int n, float tiny) {
    int i, j, k;
    int p;   // pivot row, then its offset in a
    int m;   // end of the row, then the best pivot
    k = 0;
    for (i = 0; i < n; i++) {
        perm[i] = i;
        m = k + n;
        vv[i] = __builtin_fabsf(a[k]);
        for (k++; k < m; k++) {
            float t = __builtin_fabsf(a[k]);
            if (!(t <= vv[i])) vv[i] = t;
        }
    }
    *sign = 0;
    int last = n - 1;
    for (i = 0; i < last; i++) {
        p = perm[i];
        float best = __builtin_fabsf(a[p * n + i] / vv[p]);
        m = i;
        for (j = i + 1; j < n; j++) {
            int q = perm[j];
            float t = __builtin_fabsf(a[q * n + i] / vv[q]);
            if (!(t <= best)) {
                best = t;
                m = j;
            }
        }
        if (!(best >= tiny)) return 0;
        if (m != i) {
            int tmp = perm[i];
            p = perm[m];
            perm[m] = tmp;
            perm[i] = p;
            (*sign)++;
        }
        p *= n;
        for (j = i + 1; j < n; j++) {
            int row = perm[j] * n;
            float f = a[row + i] / a[p + i];
            a[row + i] = f;
            for (k = i + 1; k < n; k++) a[row + k] -= f * a[p + k];
        }
    }
    p = perm[last];
    return __builtin_fabsf(a[p * n + i] / vv[p]) >= tiny;
}

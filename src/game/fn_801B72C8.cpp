#include "port/types.h"
// Solve with the LU factors from fn_801B7050: forward substitution into x, back substitution
// into b.
extern "C" void fn_801B72C8(F32* a, S32* perm, F32* b, F32* x, int n) {
    int i, j;
    int row;
    int p = perm[0];
    float s;
    x[p] = b[p];
    for (i = 1; i < n; i++) {
        p = perm[i];
        row = p * n;
        s = b[p];
        for (j = 0; j < i; j++) s -= a[row + j] * x[perm[j]];
        x[p] = s;
    }
    i = n - 1;
    p = perm[i];
    b[i] = x[p] / a[p * n + i];
    for (i--; i >= 0; i--) {
        p = perm[i];
        row = p * n;
        s = 0.0f;
        for (j = i + 1; j < n; j++) s += a[row + j] * b[j];
        b[i] = (x[p] - s) / a[row + i];
    }
}

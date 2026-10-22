#include "port/types.h"
// Solve with the LU factors from fn_801B7050: forward substitution into x, back substitution
// into b.
extern "C" void fn_801B72C8(F32* a, S32* perm, F32* b, F32* x, int n) {
    int i, j;
    x[perm[0]] = b[perm[0]];
    for (i = 1; i < n; i++) {
        int pi = perm[i];
        float s = b[pi];
        for (j = 0; j < i; j++) s = s - a[pi * n + j] * x[perm[j]];
        x[pi] = s;
    }
    {
        int pn = perm[n - 1];
        b[n - 1] = x[pn] / a[pn * n + n - 1];
    }
    for (i = n - 2; i >= 0; i--) {
        int pi = perm[i];
        float s = 0.0f;
        for (j = i + 1; j < n; j++) s = a[pi * n + j] * b[j] + s;
        b[i] = (x[pi] - s) / a[pi * n + i];
    }
}

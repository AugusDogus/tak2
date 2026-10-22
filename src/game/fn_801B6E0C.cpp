#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Solve (L D L^T) x = b in place, L/D from fn_801B6CAC.
extern "C" void fn_801B6E0C(F32* a, F32* b, int n) {
    int i, k;
    for (i = 1; i < n; i++) {
        float sum = b[0] * a[i];
        for (k = 1; k < i; k++) {
            int r = (k * (n * 2 - k - 1)) >> 1;
            sum = b[k] * a[r + i] + sum;
        }
        b[i] = b[i] - sum;
    }
    for (i = n - 1; i >= 0; i--) {
        float sum = 0.0f;
        int r = (i * (n * 2 - i - 1)) >> 1;
        for (k = i + 1; k < n; k++) sum = a[r + k] * b[k] + sum;
        b[i] = b[i] / a[r + i] - sum;
    }
}

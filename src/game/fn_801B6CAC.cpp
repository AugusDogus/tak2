#include "port/types.h"
// In-place LDL^T factorisation of a symmetric n x n matrix stored as packed upper-triangle rows
// (element (k,j) at k*(2n-1-k)/2 + j). Returns 0 if a pivot is smaller than eps.
extern "C" int fn_801B6CAC(F32* a, int n, float eps) {
    int i, j, k, row;
    int pos = 0;
    float sum;
    for (j = 0; j < n; j++) {
        sum = 0.0f;
        for (k = 0; k < j; k++) {
            int n2 = n << 1;
            row = (k * (n2 - k - 1)) >> 1;
            sum += a[row + k] * a[row + j] * a[row + j];
        }
        a[pos] = a[pos] - sum;
        if (!(__builtin_fabsf(a[pos]) >= eps)) return 0;
        float inv = 1.0f / a[pos];
        pos++;
        for (i = j + 1; i < n; i++) {
            sum = 0.0f;
            for (k = 0; k < j; k++) {
                int n2 = n << 1;
                row = (k * (n2 - k - 1)) >> 1;
                sum += a[row + k] * a[row + j] * a[row + i];
            }
            a[pos] = inv * (a[pos] - sum);
            pos++;
        }
    }
    return 1;
}

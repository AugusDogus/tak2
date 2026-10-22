#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,f1=0.000001 PPC_POKE=0x92000000=0x40800000,0x92000004=0x3f800000,0x92000008=0x3f000000,0x9200000c=0x40400000,0x92000010=0x3e800000,0x92000014=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=4,f1=0.000001 PPC_POKE=0x92000000=0x40a00000,0x92000004=0x3f800000,0x92000008=0x3f000000,0x9200000c=0x3e4ccccd,0x92000010=0x40800000,0x92000014=0x3e99999a,0x92000018=0x3dcccccd,0x9200001c=0x40400000,0x92000020=0x3ecccccd,0x92000024=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,f1=0.000001 PPC_POKE=0x92000000=0x3f800000,0x92000004=0x40000000,0x92000008=0x00000000,0x9200000c=0x40800000,0x92000010=0x00000000,0x92000014=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1,f1=0.000001 PPC_POKE=0x92000000=0x40200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0,f1=0.000001
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=3,f1=100.0 PPC_POKE=0x92000000=0x40800000,0x92000004=0x3f800000,0x92000008=0x3f000000,0x9200000c=0x40400000,0x92000010=0x3e800000,0x92000014=0x40000000
// In-place LDL^T factorisation of a symmetric n x n matrix stored as packed upper-triangle rows
// (element (k,j) at k*(2n-1-k)/2 + j). Returns 0 if a pivot is smaller than eps.
extern "C" int fn_801B6CAC(F32* a, int n, float eps) {
    int j, pos = 0;
    for (j = 0; j < n; j++) {
        int k;
        float sum = 0.0f;
        for (k = 0; k < j; k++) {
            int r = (k * (n + n - 1 - k)) >> 1;
            sum = a[r + k] * a[r + j] * a[r + j] + sum;
        }
        float d = a[pos] - sum;
        a[pos] = d;
        if (!(__builtin_fabsf(d) >= eps)) return 0;
        pos++;
        float inv = 1.0f / d;
        int i;
        for (i = j + 1; i < n; i++) {
            float s2 = 0.0f;
            for (k = 0; k < j; k++) {
                int r = (k * (n + n - 1 - k)) >> 1;
                s2 = a[r + k] * a[r + j] * a[r + i] + s2;
            }
            a[pos] = inv * (a[pos] - s2);
            pos++;
        }
    }
    return 1;
}

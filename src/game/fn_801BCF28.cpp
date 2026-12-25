// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct { char pad[0xF8]; U32 busClock; } OSG;
extern S32 lbl_8040565C;
extern S32 lbl_8040566C;
}
// Average cost of profiler category idx over the 15-frame window (excluding the frame in progress).
extern "C" float fn_801BCF28(int arg0) {
    S32 *p;
    int ctr;
    int i;
    unsigned int sum;
    if (lbl_8040565C == 0) {
        return 0.0f;
    }
    sum = 0;
    i = 0;
    p = (S32*)(lbl_8040565C + arg0 * 0x228);
    for (ctr = 0; ctr < 15; ctr += 1) {
        if (i != lbl_8040566C) {
            sum += *p;
        }
        p += 1;
        i += 1;
    }
    return ((float)sum * 1000.0f) / ((float)((*(OSG*)0x80000000).busClock >> 2U) * 14.0f);
}

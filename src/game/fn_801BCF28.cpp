#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" { extern GP(char) lbl_8040565C; extern S32 lbl_8040566C; }
// Average cost of profiler category idx over the 15-frame window (excluding the frame in progress).
extern "C" float fn_801BCF28(int idx) {
    if (!lbl_8040565C) return 0.0f;
    S32* rec = (S32*)(lbl_8040565C + idx * 0x228);
    int skip = lbl_8040566C;
    int sum = 0;
    for (int j = 0; j < 15; j++) {
        if (j != skip) sum += rec[j];
    }
    unsigned tps = *(U32*)((char*)0x80000000 + 0xf8) >> 2;
    float a = (float)(unsigned)sum * 1000.0f;
    float b = (float)tps * 14.0f;
    return a / b;
}

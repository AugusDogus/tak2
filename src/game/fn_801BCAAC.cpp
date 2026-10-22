#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" {
extern GP(char) lbl_8040565C; extern GP(S32) lbl_80405660; extern S32 lbl_80405664, lbl_80405668, lbl_8040566C, lbl_80405670, lbl_80405674, lbl_80405678;
extern S32 lbl_80405F64, lbl_80405F68, lbl_80405F6C; extern S32 lbl_804056A0; extern GP(const char) lbl_803A6B34[6];
int fn_801B77D8(const char*, ...); int fn_801C1A48(int, const char*, ...); void fn_801BCE44(int); void fn_801BCD70(int);
}
// Per-frame profiler update: print the legend when categories changed, roll the sample ring.
extern "C" void fn_801BCAAC() {
    if (!lbl_8040565C) return;
    if (lbl_80405678) {
        int k = 0;
        fn_801B77D8("Profiler timing bars:\n");
        fn_801C1A48(lbl_804056A0, "Profiler timing bars:");
        for (; k < lbl_80405F64; k++) {
            char* name = lbl_8040565C + lbl_80405660[k] * 0x228 + 0x1dc;
            const char* col = lbl_803A6B34[k % 6];
            fn_801B77D8("   %s: %s\n", col, name);
            fn_801C1A48(lbl_804056A0, "   %s: %s", col, name);
        }
        lbl_80405678 = 0;
    }
    if (lbl_80405F68) {
        fn_801BCE44(0);
        int n = lbl_80405668;
        if (n > 0) {
            char* src = lbl_8040565C + lbl_8040566C * 4;
            char* dst = lbl_8040565C + lbl_80405670 * 4 + 0x3c;
            for (int i = n; i; i--) { *(S32*)dst = *(S32*)src; src += 0x228; dst += 0x228; }
        }
        lbl_80405670++;
        if (lbl_80405670 > 99) { lbl_80405670 = 0; lbl_80405674 = 1; }
    }
    lbl_80405F68 = 1;
    lbl_8040566C++;
    if (lbl_8040566C > 14) lbl_8040566C = 0;
    if (lbl_80405668 > 0) {
        char* p = lbl_8040565C + lbl_8040566C * 4;
        for (int i = lbl_80405668; i; i--) { *(S32*)p = 0; p += 0x228; }
    }
    lbl_80405F6C = 0;
    fn_801BCD70(0);
}

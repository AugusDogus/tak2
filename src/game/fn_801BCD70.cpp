#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" {
extern GP(char) lbl_8040565C; extern S32 lbl_80405F68; extern S32 lbl_80405F6C; extern S32 lbl_803D49F4[];
extern long long lbl_80405F48;
int fn_801BC6C4(); void fn_801BCEF0(int);
}
// Start timing profiler category idx (closes the enclosing one when nesting).
extern "C" void fn_801BCD70(int idx) {
    if (lbl_8040565C && idx != -1 && lbl_80405F68) {
        int off = idx * 0x228;
        fn_801BC6C4();
        char* rec = lbl_8040565C + off;
        if (*(S32*)(rec + 0x1d8) == 1) {
            *(long long*)(rec + 0x1d0) = lbl_80405F48;
        } else {
            if (lbl_80405F6C > 0) fn_801BCEF0(lbl_803D49F4[lbl_80405F6C - 1]);
            lbl_803D49F4[lbl_80405F6C] = idx;
            lbl_80405F6C++;
            *(long long*)(lbl_8040565C + off + 0x1d0) = lbl_80405F48;
        }
    }
}

#include "port/types.h"
extern "C" {
extern GP(char) lbl_8040565C; extern S32 lbl_80405F68; extern S32 lbl_80405F6C; extern S32 lbl_803D49F4[]; extern long long lbl_80405F48;
int fn_801BC6C4(); void fn_801BCEF0(int);
}
// Stop timing category idx and restart its parent on the nesting stack.
extern "C" void fn_801BCE44(int idx) {
    if (lbl_8040565C && idx != -1 && lbl_80405F68) {
        fn_801BC6C4();
        fn_801BCEF0(idx);
        if (*(S32*)(lbl_8040565C + idx * 0x228 + 0x1d8) != 1) {
            lbl_80405F6C = lbl_80405F6C - 1;
            if (lbl_80405F6C > 0) {
                int p = lbl_803D49F4[lbl_80405F6C - 1];
                *(long long*)(lbl_8040565C + p * 0x228 + 0x1d0) = lbl_80405F48;
            }
        }
    }
}

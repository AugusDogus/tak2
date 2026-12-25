// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
extern S32 lbl_803DAA34[];
extern S32 lbl_8040584C;

void fn_802BAE90(int arg0) {
    S32 *var_r7;
    S32 *var_r9;
    int temp_r0;
    int var_r10;
    int var_r8;

    var_r8 = 0;
    var_r10 = 0;
    if (var_r8 < (int) lbl_8040584C) {
        var_r9 = lbl_803DAA34;
        var_r7 = lbl_803DAA34;
        do {
            temp_r0 = *var_r7;
            var_r7 += 1;
            if (temp_r0 != arg0) {
                if (var_r10 != var_r8) {
                    *var_r9 = temp_r0;
                }
                var_r9 += 1;
                var_r8 += 1;
            }
            var_r10 += 1;
        } while (var_r10 < lbl_8040584C);
    }
    if (var_r8 != (int) lbl_8040584C) {
        lbl_8040584C = var_r8;
    }
}
}

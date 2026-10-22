#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
extern "C" {
extern GP(char) lbl_8040565C; extern S32 lbl_80405664; extern GP(S32) lbl_80405660; extern S32 lbl_80405668; extern S32 lbl_80405678; extern S32 lbl_80405F64;
int fn_80190E70(const char*); char* fn_80191044(char*, const char*, int);
}
// Register profiler category `idx` with a name and flags; 0 if taken or out of range.
extern "C" int fn_801BCCA8(int idx, const char* name, int flags) {
    if (lbl_8040565C && idx < lbl_80405664) {
        int off = idx * 0x228;
        if (fn_80190E70(lbl_8040565C + off + 0x1dc) == 0) {
            fn_80191044(lbl_8040565C + off + 0x1dc, name, 0x40);
            *(S32*)(lbl_8040565C + off + 0x1d8) = flags;
            lbl_80405660[lbl_80405F64] = idx;
            lbl_80405F64++;
            if (idx + 1 > lbl_80405668) lbl_80405668 = idx + 1;
            lbl_80405678 = 1;
            return 1;
        }
    }
    return 0;
}

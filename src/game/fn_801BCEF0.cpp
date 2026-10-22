#include "port/types.h"
extern "C" { extern GP(char) lbl_8040565C; extern S32 lbl_80405F4C; extern S32 lbl_8040566C; }
extern "C" void fn_801BCEF0(int idx) {
    char* rec = (char*)(idx * 0x228 + (unsigned)lbl_8040565C);
    int dt = lbl_80405F4C - *(S32*)(rec + 0x1d4);
    if (dt < 0) dt = 0;
    int s = lbl_8040566C * 4;
    *(S32*)(rec + s) = *(S32*)(rec + s) + dt;
}

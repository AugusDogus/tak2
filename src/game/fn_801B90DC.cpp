#include "port/types.h"
extern "C" { extern S32 lbl_80405624; int fn_801B960C(void*, int, int); }
extern "C" int fn_801B90DC(S32* s, void* buf, int n, S32* err) {
    if (s[0] == 1) {
zero:
        return 0;
    }
    if (fn_801B960C(buf, n, s[1])) return 1;
    if (err) *err = lbl_80405624;
    goto zero;
}

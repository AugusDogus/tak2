#include "port/types.h"
extern "C" { extern S32 lbl_80405624; int fn_801B7CB8(void*, int, int); int fn_801B94D4(void*, int, int); }
extern "C" int fn_801B9050(S32* s, void* buf, int n, S32* err) {
    int ok;
    if (s[0] == 1) ok = fn_801B7CB8(buf, n, s[1]) == n;
    else ok = fn_801B94D4(buf, n, s[1]);
    if (ok) return 1;
    if (err) *err = lbl_80405624;
    return 0;
}

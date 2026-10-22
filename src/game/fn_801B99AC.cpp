#include "port/types.h"
extern "C" { extern S32 lbl_80405624; int fn_801B9848(S32*, S32*); void fn_801BC6C4(); }
extern "C" int fn_801B99AC(S32* s, int mode, S32* a, S32* b, S32* err) {
    int q;
top:
    if (s[6] == 0) {
        lbl_80405624 = 0xb;
        s[7] = 0xb;
        if (err) *err = 0xb;
        goto one;
    }
    q = s[5];
    if (q != 0) goto busy;
    if (a) *a = s[3];
    if (b) *b = s[4];
    if (err) *err = s[7];
    s[6] = q;
one:
    return 1;
busy:
    if (mode == 0) {
        if (fn_801B9848(s, b)) goto top;
        if (err) *err = s[7];
        return 0;
    }
    if (mode < 0) {
        while (!fn_801B9848(s, 0)) {}
        goto top;
    }
    fn_801BC6C4();
    while (!fn_801B9848(s, 0)) fn_801BC6C4();
    goto top;
}

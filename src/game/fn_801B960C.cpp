#include "port/types.h"
extern "C" int lbl_80405624;
extern "C" int fn_801B960C(void* buf, int n, S32* s) {
    if (s[5] != 0) {
        lbl_80405624 = 0xc;
        s[7] = 0xc;
        return 0;
    }
    s[3] = (int)buf;
    s[4] = n;
    s[6] = 0;
    lbl_80405624 = 9;
    s[7] = 9;
    return 0;
}

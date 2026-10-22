#include "port/types.h"
extern "C" { extern S32 lbl_80405624; int DVDGetDriveStatus(); int fn_8019E91C(void*); int fn_801B97B0(int, int); }
extern "C" int fn_801B9848(S32* s, S32* out) {
    int d;
    switch (s[6]) {
    case 1: d = 2; break;
    case 3: d = 9; break;
    case 2: d = 3; break;
    }
    if (s[5] == 0) {
        s[1] = s[1] + s[4];
        return 1;
    }
    int st = DVDGetDriveStatus();
    if ((unsigned)(st - 1) <= 1 && out) *out = fn_8019E91C(&s[10]);
    int r = fn_801B97B0(st, d);
    lbl_80405624 = r;
    s[7] = r;
    return 0;
}

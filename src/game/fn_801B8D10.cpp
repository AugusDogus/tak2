#include "port/types.h"
extern "C" { extern S32 lbl_80405624; S32* fn_801B8E7C(); int fn_801B9204(S32*, int, S32*, int); }
extern "C" S32* fn_801B8D10(int name, S32* err, int mode) {
    S32* e = fn_801B8E7C();
    if (!e) {
        if (err) *err = lbl_80405624;
    } else {
        if (fn_801B9204(e, name, err, mode)) return e;
    }
    return 0;
}

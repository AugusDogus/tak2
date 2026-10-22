#include "port/types.h"
extern "C" { int fn_801B7050(F32*, S32*, S32*, F32*, int, float); void fn_801B72C8(F32*, S32*, F32*, F32*, int); }
extern "C" int fn_801B7434(F32* a, F32* b, S32* perm, F32* vv, int n, float tiny) {
    int sign;
    if (!fn_801B7050(a, perm, &sign, vv, n, tiny)) return 0;
    fn_801B72C8(a, perm, b, vv, n);
    return 1;
}

#include "port/types.h"
extern "C" { int fn_801B6CAC(F32*, int, float); void fn_801B6E0C(F32*, F32*, int); }
extern "C" int fn_801B6F38(F32* a, F32* b, int n, float eps) {
    if (fn_801B6CAC(a, n, eps)) { fn_801B6E0C(a, b, n); return 1; }
    return 0;
}

#include "port/types.h"
extern "C" { int fn_801B6CAC(F32*, int, float); void MathUtil__SolveFactoredSystem(F32*, F32*, int); }
extern "C" int MathUtil__SolveSymmetricSystem(F32* a, F32* b, int n, float eps) {
    if (fn_801B6CAC(a, n, eps)) { MathUtil__SolveFactoredSystem(a, b, n); return 1; }
    return 0;
}

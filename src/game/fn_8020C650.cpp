// ppcdiff-run: PPC_ARGS=f1=2.0,f2=3.0,f3=1.0
// ppcdiff-run: PPC_ARGS=f1=2.0,f2=1.0,f3=3.0
// ppcdiff-run: PPC_ARGS=f1=0.5,f2=1.0,f3=3.0
// ppcdiff-run: PPC_ARGS=f1=5.0,f2=1.0,f3=3.0
#include "port/types.h"
// Tests whether a lies in the (possibly wrapped) range [b, c].
extern "C" int fn_8020C650(float a, float b, float c)
{
    int r = 0;
    if (!(a > b)) {
        if (a >= c) return 1;
        if (a < b) return r;
    }
    if (a > c) return r;
    return 1;
}

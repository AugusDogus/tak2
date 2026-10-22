#include "port/types.h"
extern "C" int fn_8020CAE0(int n);
// Random integer in [a, b) offset from a (a when b <= a).
extern "C" int fn_8020CB54(int a, int b)
{
    int r;
    if (a < b) r = a + fn_8020CAE0(b - a);
    else r = a;
    return r;
}

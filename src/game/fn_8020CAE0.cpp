#include "port/types.h"
extern "C" int fn_8020CA40(void);
// Random integer modulo n (0 when n is 0).
extern "C" int fn_8020CAE0(int n)
{
    int r;
    if (n) r = fn_8020CA40() % n;
    else r = 0;
    return r;
}

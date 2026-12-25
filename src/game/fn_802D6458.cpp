// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "port/types.h"
extern "C" int fn_802D6458(const signed char* a, const signed char* b)
{
    if (a == b) return 0;
    if (a && !b) return *a;
    if (b && !a) return -*b;
    int i = 0;
    while (a[i] == b[i]) {
        if (a[i] == 0) return 0;
        i++;
    }
    return b[i] - a[i];
}

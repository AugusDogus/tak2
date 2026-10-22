// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_802D6458(char* a, char* b)
{
    if (a == b) return 0;
    if (a) {
        if (!b) return *a;
    } else {
        if (b) return -*b;
        return 0;
    }
    if (b == 0) return 0;
    int i = 0;
    for (;;) {
        if ((unsigned char)a[i] != (unsigned char)b[i]) break;
        if ((unsigned char)a[i] == 0) return 0;
        i++;
    }
    return (signed char)b[i] - (signed char)a[i];
}

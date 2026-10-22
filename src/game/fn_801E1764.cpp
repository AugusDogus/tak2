#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_802AB544=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
extern "C" {
int fn_802AB544(void*, void*);
char* fn_802AB650(void*, void*);
char* fn_802AB73C(void*, void*, S32*);
void fn_802AB564(void*, void*, int);
int fn_80190C20(char*, char*);
}
extern "C" void fn_801E1764(void* a, void* b)
{
    char* s1 = 0;
    int own1 = 0;
    int k = fn_802AB544(a, b);
    if (k == 1)
        s1 = fn_802AB650(a, b);
    else if (k >= 3 && k <= 5)
        s1 = fn_802AB73C(a, b, &own1);
    char* s2 = 0;
    int own2 = 0;
    k = fn_802AB544(a, b);
    if (k == 1)
        s2 = fn_802AB650(a, b);
    else if (k >= 3 && k <= 5)
        s2 = fn_802AB73C(a, b, &own2);
    if (s2 == 0 || s1 == 0)
        fn_802AB564(a, b, 1);
    else
        fn_802AB564(a, b, fn_80190C20(s2, s1));
    if (own2 && s2)
        delete[] s2;
    if (own1 && s1)
        delete[] s1;
}

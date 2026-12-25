// ppcdiff-run: PPC_RET=fn_802AB544=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
int fn_802AB544(void* o, int ch);
char* fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AB564(void* o, int ch, int v);
int fn_80190C20(const char* a, const char* b);   // strcmp
void fn_801BBA44(void* p);   // operator delete[]
}
// Pushes strcmp of the two string arguments, 1 when one is missing.
extern "C" void fn_801E1764(char* o, int ch)
{
    char* s1 = 0;
    int own1 = 0;
    switch (fn_802AB544(o, ch)) {
    case 1:
        s1 = fn_802AB650(o, ch);
        break;
    case 3:
    case 4:
    case 5:
        s1 = fn_802AB73C(o, ch, &own1);
        break;
    }
    char* s2 = 0;
    int own2 = 0;
    switch (fn_802AB544(o, ch)) {
    case 1:
        s2 = fn_802AB650(o, ch);
        break;
    case 3:
    case 4:
    case 5:
        s2 = fn_802AB73C(o, ch, &own2);
        break;
    }
    if (!s2 || !s1)
        fn_802AB564(o, ch, 1);
    else
        fn_802AB564(o, ch, fn_80190C20(s2, s1));
    if (own2 && s2) fn_801BBA44(s2);
    if (own1 && s1) fn_801BBA44(s1);
}

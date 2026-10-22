#include "port/types.h"
extern "C" {
int fn_802AB73C(void* o, int ch, S32* own);
void fn_801BBA44(void* p);   // operator delete[]
}
// Reads two name arguments (sharing one ownership flag) and frees them.
extern "C" void fn_801DF054(char* o, int ch)
{
    int own;
    int a = fn_802AB73C(o, ch, &own);
    int b = fn_802AB73C(o, ch, &own);
    if (own) {
        if (b) fn_801BBA44((void*)b);
        if (a) fn_801BBA44((void*)a);
    }
}

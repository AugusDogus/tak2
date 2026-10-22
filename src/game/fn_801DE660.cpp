#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801CBA50(char* reg, char* name, int kind, int deep);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to 1 when the global registry has an object of the name argument, else 0.
extern "C" void fn_801DE660(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    if (fn_801CBA50(lbl_803D53E4, name, 0, 0) == 0) fn_802AB564(o, ch, 0);
    else fn_802AB564(o, ch, 1);
    if (own && name) fn_801BBA44(name);
}

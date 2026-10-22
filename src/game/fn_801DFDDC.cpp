#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801CBA50(char* reg, char* name, int kind, int deep);
void fn_802AB564(void* o, int ch, char* v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to the registry object of the name argument.
extern "C" void fn_801DFDDC(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* r = fn_801CBA50(lbl_803D53E4, name, 0, 0);
    if (own && name) fn_801BBA44(name);
    fn_802AB564(o, ch, r);
}

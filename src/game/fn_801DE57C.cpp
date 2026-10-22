#include "port/types.h"
extern "C" {
extern char lbl_803D53E4[];
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801CBA50(char* reg, char* name, int kind, int deep);
void fn_80275DE0(char* p);
void fn_801BBA44(void* p);   // operator delete[]
}
// Looks the name argument up in the global registry and calls fn_80275DE0 on the object found.
extern "C" void fn_801DE57C(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* r = fn_801CBA50(lbl_803D53E4, name, 0, 0);
    if (r) fn_80275DE0(r);
    if (own && name) fn_801BBA44(name);
}

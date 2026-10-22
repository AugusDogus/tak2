#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5A28(const char* name);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to 1 when a global object of the name argument exists.
extern "C" void fn_801DFD48(char* o, int ch)
{
    int own;
    int found = 0;
    char* name = fn_802AB73C(o, ch, &own);
    char* r = 0;
    if (name) r = fn_801D5A28(name);
    if (r) found = 1;
    if (own && name) fn_801BBA44(name);
    fn_802AB564(o, ch, found);
}

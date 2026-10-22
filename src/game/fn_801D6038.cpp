#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_802ABC38(void* o, int ch, char* name);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets channel ch from a name argument (looked up by fn_802ABC38); frees the name when the callee handed over ownership.
extern "C" void fn_801D6038(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    int v = fn_802ABC38(o, ch, name);
    fn_802AB564(o, ch, v);
    if (own && name) fn_801BBA44(name);
}

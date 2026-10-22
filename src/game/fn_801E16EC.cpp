#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Pushes 1 when the name argument is absent or empty.
extern "C" void fn_801E16EC(char* o, int ch)
{
    int own;
    int empty = 0;
    char* name = fn_802AB73C(o, ch, &own);
    if (!name || !*(unsigned char*)name) empty = 1;
    if (own && name) fn_801BBA44(name);
    fn_802AB564(o, ch, empty);
}

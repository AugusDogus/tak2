#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_80251500(char* g, char* name);
void fn_801BBA44(void* p);   // operator delete[]
}
// Passes the name argument to fn_80251500 together with the owner's block.
extern "C" void fn_801D8C18(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    fn_80251500(PORT_F(char*, o, 0xc8), name);
    if (own && name) fn_801BBA44(name);
}

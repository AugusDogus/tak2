#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_80207D58(char* g, char* name, int z);
void fn_801BB9E0(void* p);   // operator delete
}
// Passes the name argument to fn_80207D58 with the owner's block; frees the name when owned.
extern "C" void fn_801DA86C(char* o, int ch)
{
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    fn_80207D58(PORT_F(char*, o, 0xc8), name, 0);
    if (own) fn_801BB9E0(name);
}

#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);

void fn_802AB940(char* blk, int w, char* name, int v);

void fn_801BBA44(void* p);   // operator delete[]
}
// Calls fn_802AB940 on the owner's data block with two channel values and the name argument.
extern "C" void fn_801DB320(char* o, int ch)
{
    int own;
    int w = fn_802AB650(o, ch);
    int v = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    fn_802AB940(PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80), w, name, v);
    if (own && name) fn_801BBA44(name);
}

#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
float fn_802ABB10(char* blk, int w, char* name);
void fn_802AB5A4(void* o, int ch, float v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Pushes the float fn_802ABB10 returns for the entry's data block and the name argument.
extern "C" void fn_801DB07C(char* o, int ch)
{
    int own;
    char* e = fn_801D5FBC(o, ch, 0);
    char* name = fn_802AB73C(o, ch, &own);
    float f = fn_802ABB10(PORT_F(char*, e, 0x80), 3, name);
    if (own && name) fn_801BBA44(name);
    fn_802AB5A4(o, ch, f);
}

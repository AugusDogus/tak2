#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB988(char* blk, int w, char* name, float v);

void fn_801BBA44(void* p);   // operator delete[]
}
// Calls fn_802AB988 on the entry's data block with an integer, a float and the name argument.
extern "C" void fn_801DB444(char* o, int ch)
{
    int own;
    int w = fn_802AB650(o, ch);
    float f = fn_802AB6B8(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    fn_802AB988(PORT_F(char*, e, 0x80), w, name, f);
    if (own && name) fn_801BBA44(name);
}

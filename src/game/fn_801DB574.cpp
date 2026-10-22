#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
int fn_802ABAD4(char* blk, int w, char* name);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to the result of fn_802ABAD4 for the entry's data block, an integer and the name argument.
extern "C" void fn_801DB574(char* o, int ch)
{
    int own;
    int w = fn_802AB650(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    int h = fn_802ABAD4(PORT_F(char*, e, 0x80), w, name);
    fn_802AB564(o, ch, h);
    if (own && name) fn_801BBA44(name);
}

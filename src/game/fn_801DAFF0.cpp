#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_802ABAD4(char* blk, int w, char* name);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to the result of fn_802ABAD4 for the entry's data block and the name argument.
extern "C" void fn_801DAFF0(char* o, int ch)
{
    int own;
    char* e = fn_801D5FBC(o, ch, 0);
    char* name = fn_802AB73C(o, ch, &own);
    int h = fn_802ABAD4(PORT_F(char*, e, 0x80), 3, name);
    if (own && name) fn_801BBA44(name);
    fn_802AB564(o, ch, h);
}

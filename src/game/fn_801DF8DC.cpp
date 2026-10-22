#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AF10C(int tbl, S32* out, char* name);
void fn_802AB564(void* o, int ch, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Sets the channel to the item the entry's table (+0x80 block, +0xc) holds for the name argument.
extern "C" void fn_801DF8DC(char* o, int ch)
{
    int own;
    int item;
    char* e = fn_801D5FBC(o, ch, 0);
    char* name = fn_802AB73C(o, ch, &own);
    fn_802AF10C(PORT_F(S32, PORT_F(char*, e, 0x80), 0xc), &item, name);
    fn_802AB564(o, ch, item);
    if (own && name) fn_801BBA44(name);
}

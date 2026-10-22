#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
int fn_802AB650(void* o, int ch);
void fn_802AB940(char* blk, int w, char* name, int v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Calls fn_802AB940 on the entry's data block (state byte at +0xfc / +4 has bit 1 set meanwhile) with the name and a integer channel value.
extern "C" void fn_801DADC8(char* o, int ch)
{
    int own;
    char* e = fn_801D5FBC(o, ch, 0);
    char* name = fn_802AB73C(o, ch, &own);
    int v = fn_802AB650(o, ch);
    unsigned char saved = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) |= 2;
    fn_802AB940(PORT_F(char*, e, 0x80), 3, name, v);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = saved;
    if (own && name) fn_801BBA44(name);
}

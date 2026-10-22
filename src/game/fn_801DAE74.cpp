#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
float fn_802AB6B8(void* o, int ch);
void fn_802AB988(char* blk, int w, char* name, float v);
void fn_801BBA44(void* p);   // operator delete[]
}
// Calls fn_802AB988 on the entry's data block (state byte at +0xfc / +4 has bit 1 set meanwhile) with the name and a float channel value.
extern "C" void fn_801DAE74(char* o, int ch)
{
    int own;
    char* e = fn_801D5FBC(o, ch, 0);
    char* name = fn_802AB73C(o, ch, &own);
    float v = fn_802AB6B8(o, ch);
    unsigned char saved = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) |= 2;
    fn_802AB988(PORT_F(char*, e, 0x80), 3, name, v);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = saved;
    if (own && name) fn_801BBA44(name);
}

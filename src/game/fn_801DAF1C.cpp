#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
char* fn_802AB73C(void* o, int ch, S32* own);
void fn_802AB9CC(char* blk, int w, char* n1, char* n2);
void fn_801BBA44(void* p);   // operator delete[]
}
// Calls fn_802AB9CC on the entry's data block (state byte bit 1 set meanwhile) with two names.
extern "C" void fn_801DAF1C(char* o, int ch)
{
    int own1;
    int own2;
    char* e = fn_801D5FBC(o, ch, 0);
    char* n1 = fn_802AB73C(o, ch, &own1);
    char* n2 = fn_802AB73C(o, ch, &own2);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) | 2;
    fn_802AB9CC(PORT_F(char*, e, 0x80), 3, n1, n2);
    PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) = PORT_F(U8, PORT_F(char*, PORT_F(char*, e, 0x80), 0xfc), 4) & 0xfd;
    if (own1 && n1) fn_801BBA44(n1);
    if (own2 && n2) fn_801BBA44(n2);
}

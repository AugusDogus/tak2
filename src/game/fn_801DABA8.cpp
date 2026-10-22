#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
// Copies the 16-bit field (+0x108 of the n-th 0x14-byte record of the data block) from the owner's block to the entry's.
extern "C" void fn_801DABA8(char* o, int ch)
{
    int n = fn_802AB650(o, ch);
    char* e = fn_801D5FBC(o, ch, 0);
    char* g = PORT_F(char*, o, 0xc8);
    int off = n * 0x14;
    unsigned short v = PORT_F(U16, PORT_F(char*, g, 0x80) + off, 0x108);
    PORT_F(U16, PORT_F(char*, e, 0x80) + off, 0x108) = v;
}

#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* a, int b, int c);
}
// ORs the channel value into the flag halfword at +2 of the record at +0x80.
extern "C" void fn_801E1640(char* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 0);
    int v = fn_802AB650(o, ch);
    PORT_F(U16, PORT_F(char*, p, 0x80), 2) |= v;
}

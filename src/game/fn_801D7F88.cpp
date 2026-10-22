#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
}
// ORs the channel value into the entry's flag word (+0x10c).
extern "C" void fn_801D7F88(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    char* p = fn_801D5FBC(o, ch, 0);
    PORT_F(U32, p, 0x10c) = PORT_F(U32, p, 0x10c) | v;
}

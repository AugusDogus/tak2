#include "port/types.h"
extern "C" char* fn_801D5FBC(void* o, int ch, int stop);
// Sets the entry's flag (+0x108) bit 29 and clears bit 28.
extern "C" void fn_801DB244(void* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    PORT_F(U32, e, 0x108) = (PORT_F(U32, e, 0x108) & ~0x10000000u) | 0x20000000u;
}

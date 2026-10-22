#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// ORs the channel value into the owner's flag word (+0x10 of its block).
extern "C" void fn_801D7FD8(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    char* b = PORT_F(char*, o, 0xc8);
    PORT_F(U32, b, 0x10) = PORT_F(U32, b, 0x10) | v;
}

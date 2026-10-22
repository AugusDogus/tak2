#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// Clears the channel value's bits in the owner's flag word (+0x10 of its block).
extern "C" void fn_801D8014(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    char* b = PORT_F(char*, o, 0xc8);
    PORT_F(U32, b, 0x10) = PORT_F(U32, b, 0x10) & ~v;
}

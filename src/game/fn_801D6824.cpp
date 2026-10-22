#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, int v);
// Sets channel ch to bit 0 of the flags word of the owner's data block.
extern "C" void fn_801D6824(char* o, int ch)
{
    char* b = PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80);
    fn_802AB564(o, ch, PORT_F(U16, b, 2) & 1);
}

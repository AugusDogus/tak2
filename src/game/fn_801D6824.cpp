#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
// Sets channel ch to bit 0 of the flags word of the owner's data block.
extern "C" void Actor__IsHidden(char* o, int ch)
{
    char* b = PORT_F(char*, PORT_F(char*, o, 0xc8), 0x80);
    ts_PushInt(o, ch, PORT_F(U16, b, 2) & 1);
}

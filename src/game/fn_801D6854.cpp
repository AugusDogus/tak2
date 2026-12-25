#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushInt(void* o, int ch, int v);
}
// Sets channel ch to bit 0 of the flags word of the entry's data block.
extern "C" void Actor__IsHiddenActor(char* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0);
    char* b = PORT_F(char*, p, 0x80);
    ts_PushInt(o, ch, PORT_F(U16, b, 2) & 1);
}

#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* a, int b, int c);
}
// ORs the channel value into the flag halfword at +2 of the record at +0x80.
extern "C" void Actor__SetInstanceU16Flags(char* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0);
    int v = ts_PopInt(o, ch);
    PORT_F(U16, PORT_F(char*, p, 0x80), 2) |= v;
}

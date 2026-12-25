#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, char* v);
// Sets the channel to the address of the owner's position (+0x34 of its block).
extern "C" void GetPositionPointer(char* o, int ch)
{
    ts_PushInt(o, ch, PORT_F(char*, o, 0xc8) + 0x34);
}

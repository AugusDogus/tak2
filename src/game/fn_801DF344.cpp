#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, char* v);
// Sets the channel to the address of the owner's block vector (+0x64).
extern "C" void GetVelocityPointer(char* o, int ch)
{
    ts_PushInt(o, ch, PORT_F(char*, o, 0xc8) + 0x64);
}

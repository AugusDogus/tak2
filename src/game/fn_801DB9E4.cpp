#include "port/types.h"
extern "C" void ts_PushFloat(void* o, int ch, float v);
// Pushes the owner's value (+0x438 when active (+0x4b0), else +0x4dc).
extern "C" void Floater__GetSpeed(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    if (PORT_F(S32, g, 0x4b0)) ts_PushFloat(o, ch, PORT_F(F32, g, 0x438));
    else ts_PushFloat(o, ch, PORT_F(F32, g, 0x4dc));
}

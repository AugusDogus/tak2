#include "port/types.h"
extern "C" void ts_PushFloat(void* o, int ch, float v);
// Pushes the three floats at +0x40, +0x44 and +0x48 of the owner.
extern "C" void GetPosition(char* o, int ch)
{
    ts_PushFloat(o, ch, PORT_F(F32, o, 0x40));
    ts_PushFloat(o, ch, PORT_F(F32, o, 0x44));
    ts_PushFloat(o, ch, PORT_F(F32, o, 0x48));
}

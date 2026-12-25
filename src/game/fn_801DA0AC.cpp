#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
// Sets the channel to 1 when any of the owner's three pending words (+0x20c, +0x210, +0x214) is set.
extern "C" void Simple__RotatingToAngle(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    int r = 0;
    if (PORT_F(S32, g, 0x20c) || PORT_F(S32, g, 0x210) || PORT_F(S32, g, 0x214)) r = 1;
    ts_PushInt(o, ch, r);
}

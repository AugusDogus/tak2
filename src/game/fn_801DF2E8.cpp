#include "port/types.h"
extern "C" void ts_PushFloat(void* o, int ch, float v);
// Pushes the three floats of the owner's block vector (+0x64).
extern "C" void GetVelocity(char* o, int ch)
{
    char* v = PORT_F(char*, o, 0xc8) + 0x64;
    ts_PushFloat(o, ch, PORT_F(F32, v, 0));
    ts_PushFloat(o, ch, PORT_F(F32, v, 4));
    ts_PushFloat(o, ch, PORT_F(F32, v, 8));
}

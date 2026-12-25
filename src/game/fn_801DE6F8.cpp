#include "port/types.h"
extern "C" {
char* ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the vector (z, y, x) at +0x50 of the object in the channel.
extern "C" void Instance__GetCenter(char* o, int ch)
{
    char* e = ts_PopInt(o, ch);
    F32* p = (F32*)(e + 0x50);
    ts_PushFloat(o, ch, p[2]);
    ts_PushFloat(o, ch, p[1]);
    ts_PushFloat(o, ch, PORT_F(F32, e, 0x50));
}

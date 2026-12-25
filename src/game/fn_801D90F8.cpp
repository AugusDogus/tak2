#include "port/types.h"
extern "C" {
char* ts_PopActor(void* o, int ch, int stop);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the three floats the entry's vector pointer (+0x15c) points to.
extern "C" void Protagonist__GetOBBCenterXYZ(char* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0) + 0x138;
    ts_PushFloat(o, ch, PORT_F(F32, PORT_F(char*, p, 0x24), 0));
    ts_PushFloat(o, ch, PORT_F(F32, PORT_F(char*, p, 0x24), 4));
    ts_PushFloat(o, ch, PORT_F(F32, PORT_F(char*, p, 0x24), 8));
}

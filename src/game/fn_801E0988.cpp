#include "port/types.h"
extern "C" {
char* ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the vector (z, y, x) the channel points to.
extern "C" void DeRefVect3P(char* o, int ch)
{
    char* p = ts_PopInt(o, ch);
    ts_PushFloat(o, ch, PORT_F(F32, p, 8));
    ts_PushFloat(o, ch, PORT_F(F32, p, 4));
    ts_PushFloat(o, ch, PORT_F(F32, p, 0));
}

#include "port/types.h"
extern "C" {
char* ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the vector (z, y, x) the pointer stored in the object the channel points to refers to.
extern "C" void DeRefVect3PP(char* o, int ch)
{
    char* q = PORT_F(char*, ts_PopInt(o, ch), 0);
    ts_PushFloat(o, ch, PORT_F(F32, q, 8));
    ts_PushFloat(o, ch, PORT_F(F32, q, 4));
    ts_PushFloat(o, ch, PORT_F(F32, q, 0));
}

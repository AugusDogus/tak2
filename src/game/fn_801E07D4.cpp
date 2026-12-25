#include "port/types.h"
extern "C" {
char* ts_PopInt(void* o, int ch);
void ts_PushFloat(void* o, int ch, float v);
void ts_PushInt(void* o, int ch, int v);
}
// Pushes the three floats of the vector the channel points to (-1, -1, -1 when it is 0).
extern "C" void GetNamedPointValues(char* o, int ch)
{
    char* p = ts_PopInt(o, ch);
    if (p) {
        ts_PushFloat(o, ch, PORT_F(F32, p, 0));
        ts_PushFloat(o, ch, PORT_F(F32, p, 4));
        ts_PushFloat(o, ch, PORT_F(F32, p, 8));
    } else {
        ts_PushInt(o, ch, -1);
        ts_PushInt(o, ch, -1);
        ts_PushInt(o, ch, -1);
    }
}

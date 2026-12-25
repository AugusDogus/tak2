#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int ts_PopInt(void* o, int ch);
float fn_801F488C(char* g, int n, float f1, float f2);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes fn_801F488C of two channel floats (second first) and a channel integer.
extern "C" void Mover__FindBestEscapeAngle(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    int n = ts_PopInt(o, ch);
    ts_PushFloat(o, ch, fn_801F488C(PORT_F(char*, o, 0xc8), n, b, a));
}

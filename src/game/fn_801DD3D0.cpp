#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
int fn_801F09EC(char* g, float f1, float f2);
void ts_PushInt(void* o, int ch, int v);
}
// Sets the channel to the result of fn_801F09EC for two channel floats (second first).
extern "C" void Mover__AvoidObstacle(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    int r = fn_801F09EC(PORT_F(char*, o, 0xc8), b, a);
    ts_PushInt(o, ch, r);
}

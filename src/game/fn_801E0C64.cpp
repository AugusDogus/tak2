#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
float powf(float a, float b);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes powf of two channel floats.
extern "C" void Math__Pow(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, powf(a, b));
}

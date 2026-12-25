#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
float sqrtf(float x);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the length of a channel vector.
extern "C" void GetLength(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, sqrtf(c * c + (a * a + b * b)));
}

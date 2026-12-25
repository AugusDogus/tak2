#include "port/types.h"
extern "C" {
extern char lbl_80405F88[4];   // random number generator object
float ts_PopFloat(void* o, int ch);
float RandRange(void* rng, float a, float b);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes a random float between two channel floats.
extern "C" void GetRandomNum(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, RandRange(lbl_80405F88, b, a));
}

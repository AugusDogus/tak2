#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void fn_80205F14(char* e, float x, float y, float z);
}
// Reads three channel floats (z first) and passes them (x, y, z) to fn_80205F14 for the entry.
extern "C" void Simple__RotateToZAngleActor(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    fn_80205F14(ts_PopActor(o, ch, 0), c, b, a);
}

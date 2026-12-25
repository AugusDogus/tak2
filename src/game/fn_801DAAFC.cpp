#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
void fn_80206BE4(char* g, float a, float b, int flag);
}
// Passes a flag and two floats (second first) from the channel to fn_80206BE4.
extern "C" void Simple__AlphaToTarget(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    fn_80206BE4(PORT_F(char*, o, 0xc8), b, a, flag);
}

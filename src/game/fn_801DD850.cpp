#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
float fn_801F3434(char* g, float a, float b, float c);
void ts_PushFloat(void* o, int ch, float v);
}
// Pushes the value fn_801F3434 computes from three channel floats and the owner's block.
extern "C" void Mover__AdjustHeadingToAvoidObstacles(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    ts_PushFloat(o, ch, fn_801F3434(g, a, b, c));
}

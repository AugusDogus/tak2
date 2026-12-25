#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_8020B538(char* g, float a, float b);
}
// Passes two channel floats to fn_8020B538 with the owner's block.
extern "C" void Simple__AddShadow(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    fn_8020B538(PORT_F(char*, o, 0xc8), a, b);
}

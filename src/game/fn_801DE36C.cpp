#include "port/types.h"
extern "C" {
float ts_PopFloat(void* o, int ch);
void fn_801E9488(char* g, float a, float b);
}
// Passes two channel floats (second first) to fn_801E9488 with the owner's block.
extern "C" void Mover__AlignWithGround(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    fn_801E9488(PORT_F(char*, o, 0xc8), b, a);
}

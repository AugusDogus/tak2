#include "port/types.h"
extern "C" float ts_PopFloat(void* o, int ch);
// Sets the owner's block vector (+0x64) from three channel floats (z first).
extern "C" void Simple__SetVelocity(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    F32* pv = (F32*)(g + 0x64);
    pv[2] = ts_PopFloat(o, ch);
    pv[1] = ts_PopFloat(o, ch);
    PORT_F(F32, g, 0x64) = ts_PopFloat(o, ch);
}

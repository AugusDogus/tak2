#include "port/types.h"
extern "C" float fn_802AB6B8(void* o, int ch);
// Sets the owner's block vector (+0x64) from three channel floats (z first).
extern "C" void fn_801D927C(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    F32* pv = (F32*)(g + 0x64);
    pv[2] = fn_802AB6B8(o, ch);
    pv[1] = fn_802AB6B8(o, ch);
    PORT_F(F32, g, 0x64) = fn_802AB6B8(o, ch);
}

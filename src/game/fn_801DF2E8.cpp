#include "port/types.h"
extern "C" void fn_802AB5A4(void* o, int ch, float v);
// Pushes the three floats of the owner's block vector (+0x64).
extern "C" void fn_801DF2E8(char* o, int ch)
{
    char* v = PORT_F(char*, o, 0xc8) + 0x64;
    fn_802AB5A4(o, ch, PORT_F(F32, v, 0));
    fn_802AB5A4(o, ch, PORT_F(F32, v, 4));
    fn_802AB5A4(o, ch, PORT_F(F32, v, 8));
}

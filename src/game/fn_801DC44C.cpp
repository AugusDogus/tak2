#include "port/types.h"
extern "C" {
float fn_8026BB1C(int h);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the value fn_8026BB1C returns for the owner's handle (+0x410).
extern "C" void fn_801DC44C(char* o, int ch)
{
    float v = fn_8026BB1C(PORT_F(S32, PORT_F(char*, o, 0xc8), 0x410));
    fn_802AB5A4(o, ch, v);
}

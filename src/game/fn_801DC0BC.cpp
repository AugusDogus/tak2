#include "port/types.h"
extern "C" {
float fn_8026BB1C(int h);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the owner's sub-object value (+0x1c) divided by the value fn_8026BB1C returns for its handle (+4).
extern "C" void fn_801DC0BC(char* o, int ch)
{
    char* s = PORT_F(char*, o, 0xc8) + 0x40c;
    float d = fn_8026BB1C(PORT_F(S32, s, 4));
    fn_802AB5A4(o, ch, PORT_F(F32, s, 0x1c) / d);
}

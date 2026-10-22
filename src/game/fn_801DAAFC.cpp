#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
void fn_80206BE4(char* g, float a, float b, int flag);
}
// Passes a flag and two floats (second first) from the channel to fn_80206BE4.
extern "C" void fn_801DAAFC(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    fn_80206BE4(PORT_F(char*, o, 0xc8), b, a, flag);
}

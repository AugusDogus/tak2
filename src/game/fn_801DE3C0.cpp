#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
float fn_801F488C(char* g, int n, float f1, float f2);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes fn_801F488C of two channel floats (second first) and a channel integer.
extern "C" void fn_801DE3C0(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    int n = fn_802AB650(o, ch);
    fn_802AB5A4(o, ch, fn_801F488C(PORT_F(char*, o, 0xc8), n, b, a));
}

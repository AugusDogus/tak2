#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_801F09EC(char* g, float f1, float f2);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to the result of fn_801F09EC for two channel floats (second first).
extern "C" void fn_801DD3D0(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    int r = fn_801F09EC(PORT_F(char*, o, 0xc8), b, a);
    fn_802AB564(o, ch, r);
}

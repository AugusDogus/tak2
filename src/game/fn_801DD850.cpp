#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
float fn_801F3434(char* g, float a, float b, float c);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the value fn_801F3434 computes from three channel floats and the owner's block.
extern "C" void fn_801DD850(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, fn_801F3434(g, a, b, c));
}

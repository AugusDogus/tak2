#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
float fn_8018CF54(float x);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes the length of a channel vector.
extern "C" void fn_801E04E8(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, fn_8018CF54(c * c + (a * a + b * b)));
}

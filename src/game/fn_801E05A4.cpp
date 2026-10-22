#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
float fn_8018C860(float a, float b);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes fn_8018C860 of two channel floats.
extern "C" void fn_801E05A4(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, fn_8018C860(a, b));
}

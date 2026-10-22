#include "port/types.h"
extern "C" {
extern char lbl_80405F88[4];   // random number generator object
float fn_802AB6B8(void* o, int ch);
float fn_801CDFCC(void* rng, float a, float b);
void fn_802AB5A4(void* o, int ch, float v);
}
// Pushes a random float between two channel floats.
extern "C" void fn_801E0428(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    fn_802AB5A4(o, ch, fn_801CDFCC(lbl_80405F88, b, a));
}

#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802057D4(char* e, float x, float y, float z);
}
// Reads three channel floats (z first) and passes them (x, y, z) to fn_802057D4 for the entry.
extern "C" void fn_801D9C50(char* o, int ch)
{
    float a = fn_802AB6B8(o, ch);
    float b = fn_802AB6B8(o, ch);
    float c = fn_802AB6B8(o, ch);
    fn_802057D4(fn_801D5FBC(o, ch, 0), c, b, a);
}

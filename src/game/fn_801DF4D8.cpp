#include "port/types.h"
extern "C" {
float fn_802AB6B8(void* o, int ch);
int fn_802AB650(void* o, int ch);
}
// Stores a channel float through the pointer in the channel (when it is not 0).
extern "C" void fn_801DF4D8(char* o, int ch)
{
    float v = fn_802AB6B8(o, ch);
    F32* p = (F32*)fn_802AB650(o, ch);
    if (p) *p = v;
}

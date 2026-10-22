#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_80291AE4(int h, int z);
}
// Releases the handle held in the channel.
extern "C" void fn_801D7C44(void* o, int ch)
{
    int h = fn_802AB650(o, ch);
    if (h) fn_80291AE4(h, 0);
}

#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_80294BF0(int h);
}
// Stops the object whose handle is held in the channel.
extern "C" void fn_801D7C74(void* o, int ch)
{
    int h = fn_802AB650(o, ch);
    if (h) fn_80294BF0(h);
}

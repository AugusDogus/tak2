#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_80287308(int v);
}
// Calls fn_80287308 with the channel value when it is not 0.
extern "C" void fn_801D9010(void* o, int ch)
{
    int v = fn_802AB650(o, ch);
    if (v) fn_80287308(v);
}

#include "port/types.h"
extern "C" int fn_802AB650(void* o, int ch);
// Stores a channel integer through the pointer in the channel (when it is not 0).
extern "C" void fn_801DF48C(char* o, int ch)
{
    int v = fn_802AB650(o, ch);
    S32* p = (S32*)fn_802AB650(o, ch);
    if (p) *p = v;
}

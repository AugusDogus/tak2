#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
int fn_80287308(int v);
}
// Calls fn_80287308 with the channel value when it is not 0.
extern "C" void Protagonist__DestroyAttacher(void* o, int ch)
{
    int v = ts_PopInt(o, ch);
    if (v) fn_80287308(v);
}

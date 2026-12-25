#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
void fn_802A4D0C(int v, int flag);
}
// Calls fn_802A4D0C with the second channel value and the first as a flag.
extern "C" void Actor__DeactivateSwoosh(void* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    fn_802A4D0C(ts_PopInt(o, ch), flag);
}

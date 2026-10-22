#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_802A590C(void* o, int ch, int v, int flag);
}
// Passes the channel value shifted into the high half-word (<< 8 of its low byte) and a flag to fn_802A590C.
extern "C" void fn_801DFFE4(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    int v = fn_802AB650(o, ch);
    fn_802A590C(o, ch, (v & 0xff) << 8, flag);
}

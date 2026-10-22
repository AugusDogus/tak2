#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_802A4E00(int v, int flag);
}
// Calls fn_802A4E00 with the second channel value and the first as a flag.
extern "C" void fn_801D83AC(void* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    fn_802A4E00(fn_802AB650(o, ch), flag);
}

#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to the 16-bit field (+0xa) of the n-th record pointer (table at +0xf0).
extern "C" void fn_801DF394(char* o, int ch)
{
    int n = fn_802AB650(o, ch);
    GP(char)* tab = (GP(char)*)(o + 0xf0);
    fn_802AB564(o, ch, PORT_F(S16, tab[n], 0xa));
}

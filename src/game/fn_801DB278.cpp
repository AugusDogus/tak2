#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to 1 when the entry's word at +0x250 is set, else 0.
extern "C" void fn_801DB278(void* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    if (PORT_F(S32, e, 0x250)) fn_802AB564(o, ch, 1);
    else fn_802AB564(o, ch, 0);
}

#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_802AB564(void* o, int ch, int v);
}
// Sets the channel to 1 when either of the entry's sub-object words (+0x40c: +0x78, +0x7c) is set.
extern "C" void fn_801DCD58(char* o, int ch)
{
    char* s = fn_801D5FBC(o, ch, 0) + 0x40c;
    int r = 0;
    if (PORT_F(S32, s, 0x7c) || PORT_F(S32, s, 0x78)) r = 1;
    fn_802AB564(o, ch, r);
}

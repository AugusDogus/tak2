#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, int v);
// Sets the channel to 1 when either of the owner's sub-object words (+0x40c: +0x78, +0x7c) is set.
extern "C" void fn_801DC490(char* o, int ch)
{
    char* s = PORT_F(char*, o, 0xc8) + 0x40c;
    int r = 0;
    if (PORT_F(S32, s, 0x7c) || PORT_F(S32, s, 0x78)) r = 1;
    fn_802AB564(o, ch, r);
}

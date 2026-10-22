#include "port/types.h"
extern "C" void fn_802AB564(void* o, int ch, int v);
// Sets the channel to 1 when the owner's word at +0x410 is set, else 0.
extern "C" void fn_801DBC90(char* o, int ch)
{
    if (PORT_F(S32, PORT_F(char*, o, 0xc8), 0x410)) fn_802AB564(o, ch, 1);
    else fn_802AB564(o, ch, 0);
}

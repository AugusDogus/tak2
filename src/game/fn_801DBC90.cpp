#include "port/types.h"
extern "C" void ts_PushInt(void* o, int ch, int v);
// Sets the channel to 1 when the owner's word at +0x410 is set, else 0.
extern "C" void Floater__HasPath(char* o, int ch)
{
    if (PORT_F(S32, PORT_F(char*, o, 0xc8), 0x410)) ts_PushInt(o, ch, 1);
    else ts_PushInt(o, ch, 0);
}

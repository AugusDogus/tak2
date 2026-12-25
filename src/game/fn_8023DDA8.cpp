#include "port/types.h"
extern "C" int SfxPlayer__StopVoice(int h, void* p);
// Releases the handle (+4) with the slot at +8 and clears it.
extern "C" void fn_8023DDA8(char* o)
{
    SfxPlayer__StopVoice(PORT_F(S32, o, 4), o + 8);
    PORT_F(S32, o, 8) = 0;
}

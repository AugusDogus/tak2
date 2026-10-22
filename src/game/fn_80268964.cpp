#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_802625C8(void* m);
// When active, pauses the member (+8); sets the paused flag (+0x44).
extern "C" void fn_80268964(char* o)
{
    if (PORT_F(S32, o, 0x20) == 1) fn_802625C8(PORT_F(char*, o, 8));
    PORT_F(S32, o, 0x44) = 1;
}

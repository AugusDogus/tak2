#include "port/types.h"
#include "game/vtab.h"
extern "C" int SoundChannel__SetPan(void* p, float f);
// Applies the value (+0x58) to the member (+8) when present.
extern "C" void fn_802676F8(char* o)
{
    char* m = PORT_F(char*, o, 8);
    if (m) SoundChannel__SetPan(m, PORT_F(F32, o, 0x58));
}

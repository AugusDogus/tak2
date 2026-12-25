#include "port/types.h"
#include "game/vtab.h"
// True when the handle exists and (the flag at +0x10 is set or the handle's count is non-zero).
extern "C" int SoundChannel__IsPlaying(char* o)
{
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (!h) return 0;
    if (!PORT_F(S32, o, 0x10)) {
        if (PORT_F(U16, h, 0x146) == 0) return 0;
    }
    return 1;
}

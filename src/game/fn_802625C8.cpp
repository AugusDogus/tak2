#include "port/types.h"
#include "game/vtab.h"
extern "C" void AXSetVoiceState(void* h, int v);
// Stops the handle when it has a non-zero count (+0x146), recording the flag at +0x10; returns 1.
extern "C" int SoundChannel__Pause(char* o)
{
    char* m = PORT_F(char*, o, 0x1c);
    char* h = PORT_F(char*, m, 8);
    if (!h) {
        PORT_F(S32, o, 0x10) = (int)h;
    } else if (PORT_F(U16, h, 0x146)) {
        PORT_F(S32, o, 0x10) = 1;
        AXSetVoiceState(PORT_F(char*, m, 8), 0);
    }
    return 1;
}

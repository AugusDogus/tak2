#include "port/types.h"
#include "game/vtab.h"
extern "C" void AXSetVoiceState(void* h, int v);
// Restarts the handle when stopped (+0x10) and its position (+0x1b2) has passed the limit; returns 1.
extern "C" int SoundChannel__Resume(char* o)
{
    if (PORT_F(S32, o, 0x10)) {
        PORT_F(S32, o, 0x10) = 0;
        char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
        if (h) {
            unsigned pos = PORT_F(U32, h, 0x1b2);
            if (pos >= PORT_F(U32, PORT_F(char*, o, 0x14), 0xc)) AXSetVoiceState(h, 1);
        }
    }
    return 1;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" void AXSetVoiceState(void* h, int v);
// Clears the state and stops the handle (+0x1c0); returns 1.
extern "C" int AxStream__Stop(char* o)
{
    char* h = PORT_F(char*, o, 0x1c0);
    if (h) {
        int z = 0;
        PORT_F(S32, o, 0x1d0) = z;
        PORT_F(S32, o, 0x1cc) = z;
        AXSetVoiceState(h, 0);
    }
    return 1;
}

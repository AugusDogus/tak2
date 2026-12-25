#include "port/types.h"
#include "game/vtab.h"
extern "C" void AXSetVoiceState(void* h, int v);
// Stops the handle (+0x1c0).
extern "C" void fn_8026347C(char* o)
{
    char* h = PORT_F(char*, o, 0x1c0);
    if (h) AXSetVoiceState(h, 0);
}

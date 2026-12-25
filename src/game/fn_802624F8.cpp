#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void AXSetVoicePriority(void* h, int v);
void AXSetVoiceState(void* h, int v);
}
// Updates the handle (+8 of the record at +0x1c): optionally sets 0x1f, then enables it; returns 1.
extern "C" int SoundChannel__Start(char* o, int on)
{
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (h) {
        if (on) AXSetVoicePriority(h, 0x1f);
        AXSetVoiceState(PORT_F(char*, PORT_F(char*, o, 0x1c), 8), 1);
    }
    return 1;
}

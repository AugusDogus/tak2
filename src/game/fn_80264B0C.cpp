#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80269408(void* l, void* o);
char* SoundGroup__NextVoiceForPlayer(void* l, void* o, void* n);
void Voice__StopChannel(void* n);
}
// Runs Voice__StopChannel on every entry of the object's list.
extern "C" int SfxPlayer__StopAllVoices(char* o)
{
    char* n = fn_80269408(PORT_F(char*, o, 0x24), o);
    if (n) do {
        Voice__StopChannel(n);
        n = SoundGroup__NextVoiceForPlayer(PORT_F(char*, o, 0x24), o, n);
    } while (n);
}

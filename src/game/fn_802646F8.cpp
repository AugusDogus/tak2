#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* fn_80269408(void* l, void* o);
char* SoundGroup__NextVoiceForPlayer(void* l, void* o, void* n);
int fn_802685A8(void* n);
char* fn_80268490(void* n);
int strcasecmp(const char* a, const char* b);   // strcmp
}
// Finds the entry of the object with the given name that is not hidden.
extern "C" char* ActorSfxPlayer__FindPlayingVoice(char* o, const char* name)
{
    char* n = fn_80269408(PORT_F(char*, o, 0x24), o);
    if (n) do {
        if (!fn_802685A8(n)) {
            if (!strcasecmp(fn_80268490(n), name)) return n;
        }
        n = SoundGroup__NextVoiceForPlayer(PORT_F(char*, o, 0x24), o, n);
    } while (n);
    return 0;
}

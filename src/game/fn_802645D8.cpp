#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* ActorSfxPlayer__FindPlayingVoice(void* o, int);
char* fn_8026884C(void* p);
void Voice__StopChannel(void* p);
int VoiceHandle__Destroy(void* p, int v);
}
// Unregisters the object's entry (and releases its sub-entry); returns whether there was one.
extern "C" int ActorSfxPlayer__StopSound(char* o, int pa4)
{
    char* q = ActorSfxPlayer__FindPlayingVoice(o, pa4);
    int r = 0;
    if (q) {
        char* a = fn_8026884C(q);
        Voice__StopChannel(q);
        if (a) VoiceHandle__Destroy(a, 3);
        r = 1;
    }
    return r;
}

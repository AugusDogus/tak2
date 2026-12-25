#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* SfxPlayer__GetVoice(int a, void* p);
void Voice__StopChannel(void* p);
int VoiceHandle__Destroy(void* p, int v);
}
// Releases the entry referenced by the pointer slot and clears it.
extern "C" int SfxPlayer__StopVoice(int a, GP(char)* pp)
{
    char* q = SfxPlayer__GetVoice(a, *pp);
    if (q) Voice__StopChannel(q);
    if (*pp) VoiceHandle__Destroy(*pp, 3);
    *pp = 0;
}

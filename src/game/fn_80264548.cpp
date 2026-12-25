#include "port/types.h"
extern "C" {
int ActorSfxPlayer__FindPlayingVoice(void* o, int);
int SfxPlayer__CreateVoiceForSound(void* o, int a);
}
extern "C" int fn_80264548(char* o, int a)
{
    if (ActorSfxPlayer__FindPlayingVoice(o, a) == 0) return SfxPlayer__CreateVoiceForSound(o, a);
    return 0;
}

#include "port/types.h"
#include "game/vtab.h"
extern "C" {
char* SfxPlayer__GetVoice(int a, int b);
void fn_80268768(void* e, float a, float b);
}
// Forwards the two floats to the entry when it resolves; returns whether it did.
extern "C" int SfxPlayer__SetVoiceVolumeAndPitch(int a, int b, float x, float y)
{
    char* r = SfxPlayer__GetVoice(a, b);
    if (!r) return 0;
    fn_80268768(r, x, y);
    return 1;
}

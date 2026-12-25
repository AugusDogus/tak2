#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int SoundChannel__SetVolume(void* o, float f);
int SoundChannel__SetPan(void* o, float f);
}
// Applies both values; true when both succeeded.
extern "C" int SoundChannel__SetVolumeAndPan(char* o, float a, float b)
{
    int x = SoundChannel__SetVolume(o, a);
    int y = SoundChannel__SetPan(o, b);
    return (x != 0) & (y != 0);
}

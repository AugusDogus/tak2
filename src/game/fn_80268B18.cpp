#include "port/types.h"
#include "game/vtab.h"
extern "C" int SoundChannel__SetVolume(void* c, float f);
struct Ob { char d[0x54]; VS6(a) virtual float Get(); };   // vptr at +0x54, slot 6
// Pushes the virtual's value to the member (+8) when present.
extern "C" void Voice__ApplyVolume(char* o)
{
    char* c = PORT_F(char*, o, 8);
    if (c) {
        float v = ((Ob*)o)->Get();
        SoundChannel__SetVolume(c, v);
    }
}

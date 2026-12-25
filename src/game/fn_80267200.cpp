#include "port/types.h"
#include "game/vtab.h"
struct Ob { char d[0x54]; VS1(a) virtual int State(); };
extern "C" char* SoundGroup__CastToVoice3D(int a, char* p)
{
    char* r;
    if (p) {
        if (((Ob*)p)->State() == 1) r = p;
        else r = 0;
    } else {
        r = 0;
    }
    return r;
}

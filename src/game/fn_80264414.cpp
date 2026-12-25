#include "port/types.h"
#include "game/vtab.h"
extern "C" char* SfxPlayer__GetVoice(int, int);
struct Ob { char d[0x54]; VS1(a) virtual int State(); };
extern "C" char* Sfx3DPlayer__GetVoice(int pa3, int pa4)
{
    char* p = SfxPlayer__GetVoice(pa3, pa4);
    char* r;
    if (p) {
        if (((Ob*)p)->State() == 1) r = p;
        else r = 0;
    } else {
        r = 0;
    }
    return r;
}

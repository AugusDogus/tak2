#include "port/types.h"
extern "C" char* SfxPlayer__GetVoice(int, int);
extern "C" char* fn_80264024(int pa3, int pa4)
{
    char* r = SfxPlayer__GetVoice(pa3, pa4);
    if (r == 0) return 0;
    return r;
}

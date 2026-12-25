#include "port/types.h"
extern "C" char* SfxPlayer__GetVoice(int a, int b);
// True when the lookup succeeds.
extern "C" int fn_80264A50(int a, int b)
{
    return SfxPlayer__GetVoice(a, b) != 0;
}

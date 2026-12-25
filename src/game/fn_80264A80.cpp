#include "port/types.h"
extern "C" {
char* SfxPlayer__GetVoice(int a, int b);
int fn_8026849C(void* p);
}
// Resolves the entry and queries it (0 when none).
extern "C" int fn_80264A80(int a, int b)
{
    char* r = SfxPlayer__GetVoice(a, b);
    return r ? fn_8026849C(r) : 0;
}

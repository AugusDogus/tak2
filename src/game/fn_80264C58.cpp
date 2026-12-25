#include "port/types.h"
extern "C" {
char* fn_8026A61C(void* p);
int fn_80268480(void* p);
}
// Resolves the entry for the handle and returns it when it belongs to the owner a.
extern "C" char* SfxPlayer__GetVoice(int a, char* b)
{
    if (!b) return 0;
    char* c = fn_8026A61C(b);
    if (!c) return 0;
    if (fn_80268480(c) != a) return 0;
    return c;
}

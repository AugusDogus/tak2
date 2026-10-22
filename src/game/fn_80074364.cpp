#include "port/types.h"
struct Actor { char pad[0x3f8]; S32 seen[3]; };
// Bit mask of the three per-slot "seen" flags.
extern "C" int fn_80074364(void* o, Actor* x)
{
    int m = 0;
    S32* p = x->seen;
    for (int i = 0; i < 3; i++)
        if (*p++) m |= (unsigned char)(1 << i);
    return m;
}

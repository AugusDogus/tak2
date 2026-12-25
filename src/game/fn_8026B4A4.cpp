#include "port/types.h"
extern "C" void SoundFlags__Set(U32* p, unsigned m, int set)
{
    if (set) *p |= m;
    else *p &= ~m;
}

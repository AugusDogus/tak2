#include "port/types.h"
extern "C" void fn_8026B4A4(U32* p, unsigned m, int set)
{
    if (set) *p |= m;
    else *p &= ~m;
}

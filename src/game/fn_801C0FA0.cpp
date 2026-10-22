#include "port/types.h"
extern "C" void fn_8026A5CC(void*, int);   // release
// Store handle h in *ph, or release it when there is nowhere to keep it.
extern "C" void fn_801C0FA0(GP(void)* ph, void* h)
{
    if (ph) *ph = h;
    else if (h) fn_8026A5CC(h, 3);
}

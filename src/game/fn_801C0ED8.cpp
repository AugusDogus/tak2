#include "port/types.h"
extern "C" void fn_8026A5CC(void*, int);   // release
extern "C" void fn_801C0ED8(GP(void)* ph)
{
    if (*ph) fn_8026A5CC(*ph, 3);
    *ph = 0;
}

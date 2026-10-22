#include "port/types.h"
extern "C" void fn_801BAC74(void* p);
// Free p when it is not null.
extern "C" void fn_801CF170(void* p)
{
    if (p) fn_801BAC74(p);
}

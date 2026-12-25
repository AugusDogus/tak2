#include "port/types.h"
extern "C" int MemFree(void* p);
// Free p when it is not null.
extern "C" void fn_801CF170(void* p)
{
    if (p) MemFree(p);
}

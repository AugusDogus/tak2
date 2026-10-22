#include "port/types.h"
extern "C" {
void* fn_802751C8(void* p);
int fn_80274C38(void* p, int z);
}
// Releases the resource of b (looked up through fn_802751C8).
extern "C" int fn_801CB5D4(void* self, void* b)
{
    return fn_80274C38(fn_802751C8(b), 0);
}

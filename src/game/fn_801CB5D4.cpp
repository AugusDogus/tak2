#include "port/types.h"
extern "C" {
void* Database__FindFileContainingObject(void* p);
int fn_80274C38(void* p, int z);
}
// Releases the resource of b (looked up through Database__FindFileContainingObject).
extern "C" int fn_801CB5D4(void* self, void* b)
{
    return fn_80274C38(Database__FindFileContainingObject(b), 0);
}

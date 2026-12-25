#include "port/types.h"
struct Counter { S32 pad; S32 next; S32 enabled; };
// Next id from the counter, 0x7fffffff when disabled.
extern "C" int IdGenerator__Allocate(Counter* c)
{
    int r;
    if (c->enabled) r = c->next++;
    else r = 0x7fffffff;
    return r;
}

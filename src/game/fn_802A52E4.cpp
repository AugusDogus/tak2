#include "port/types.h"
struct Counter { S32 next; S32 start; S32 enabled; };
// Reset the counter to its start value when enabled.
extern "C" void fn_802A52E4(Counter* c)
{
    if (c->enabled) c->next = c->start;
}

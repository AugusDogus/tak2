#include "port/types.h"
struct N { GP(N) prev; GP(N) next; };
extern "C" void UiKeyframe__Destroy(N* n, int flags)
{
    if (n->prev) n->prev->next = n->next;
    if (n->next) n->next->prev = n->prev;
    if (flags & 1) delete n;
}

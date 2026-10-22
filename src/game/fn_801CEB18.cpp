#include "port/types.h"
struct Lst { GP(Lst) prev; GP(Lst) next; };
// Insert n right after the list head o.
extern "C" void fn_801CEB18(Lst* o, Lst* n)
{
    n->prev = o;
    n->next = o->next;
    o->next = n;
}

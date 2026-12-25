#include "port/types.h"
struct L { GP(L) parent; GP(L) first; GP(L) next; GP(L) prev; };
extern "C" void EzNode__Unlink(L* n)
{
    L* p = n->parent;
    if (p && p->first == n) p->first = n->next;
    if (n->prev) n->prev->next = n->next;
    if (n->next) n->next->prev = n->prev;
    n->parent = 0;
    n->next = 0;
    n->prev = 0;
}

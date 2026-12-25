#include "port/types.h"
struct L { GP(L) parent; GP(L) first; GP(L) next; GP(L) prev; };
extern "C" void Sphere__RemoveFromParent(L* n)
{
    L* p = n->parent;
    if (p && p->first == n) p->first = n->next;
    if (n->next) n->next->prev = n->prev;
    if (n->prev) n->prev->next = n->next;
    n->parent = 0;
    n->next = 0;
    n->prev = 0;
}

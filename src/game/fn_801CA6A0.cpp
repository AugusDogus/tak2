#include "port/types.h"
struct LNode { char pad[8]; GP(LNode) next; GP(LNode) prev; };
struct LList { char pad[4]; GP(LNode) tail; };
// Unlink n from the list.
extern "C" void EventDispatcher__UnlinkListener(LList* l, LNode* n)
{
    if (n->next) n->next->prev = n->prev;
    if (n->prev) n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    n->next = 0;
    n->prev = 0;
}

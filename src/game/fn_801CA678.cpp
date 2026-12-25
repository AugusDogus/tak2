#include "port/types.h"
struct LNode { char pad[8]; GP(LNode) next; GP(LNode) prev; };
struct LList { char pad[4]; GP(LNode) tail; };
// Append n to the list's tail (n->next = 0, n->prev = old tail).
extern "C" void EventDispatcher__LinkListener(LList* l, LNode* n)
{
    n->next = 0;
    n->prev = l->tail;
    if (l->tail) l->tail->next = n;
    l->tail = n;
}

#include "port/types.h"
extern "C" void Heap_Delete(void* p);   // operator delete
struct Node { char pad[8]; GP(Node) next; };
struct List {
    GP(List) prev;
    GP(List) next;
    GP(Node) head;
};
extern "C" void fn_80280F24(List* o, int flags)
{
    if (o->prev) o->prev->next = o->next;
    if (o->next) o->next->prev = o->prev;
    Node* n = o->head;
    for (Node* nx; n; n = nx) {
        nx = n->next;
        delete n;
    }
    if (flags & 1) delete o;
}

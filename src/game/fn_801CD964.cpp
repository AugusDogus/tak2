#include "port/types.h"
extern "C" void Heap_Delete(void* p);    // operator delete
struct Base { char pad[0x18]; virtual ~Base(); };
struct Item : Base { char pad2[4]; GP(Item) next; };
struct List { GP(Item) head; };
// Destroy every item of the list; deleting form when flags & 1.
extern "C" void TuningTableList__Destroy(List* l, int flags)
{
    Item* n = l->head;
    while (n) {
        Item* c = n;
        n = c->next;
        if (c) delete c;
    }
    if (flags & 1) Heap_Delete(l);
}

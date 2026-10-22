#include "port/types.h"
struct Item { char pad[0x20]; GP(Item) next; };
struct List { GP(Item) head; };
// Push it on the front of the list.
extern "C" void fn_801CDA84(List* l, Item* it)
{
    it->next = l->head;
    l->head = it;
}

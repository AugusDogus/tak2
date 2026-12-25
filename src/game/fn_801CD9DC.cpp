#include "port/types.h"
#include "game/vtab.h"
extern "C" int strcmp(const char* a, const char* b);
// Item: vptr at +0x18 (slot 3 = Key), name at +0x1c, next at +0x20.
struct Base {
    char pad[0x18];
    VS3(a) virtual int Key();
};
struct Item : Base { GP(char) name; GP(Item) next; };
struct List { GP(Item) head; };
// Find the item called name whose Key() equals key; 0 when absent.
extern "C" Item* TuningTable__FindByName(List* l, const char* name, int key)
{
    if (name && *name) {
        for (Item* n = l->head; n; n = n->next) {
            if (n->name && *n->name && strcmp(name, n->name) == 0 && key == n->Key()) return n;
        }
    }
    return 0;
}

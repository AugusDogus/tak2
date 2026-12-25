#include "port/types.h"
struct Item { GP(Item) next; S32 key; S16 pad8; U16 flags; };
struct ItemList { GP(Item) head; S32 a; S32 b; };
struct Group { GP(Group) next; S32 key; S32 pad8; ItemList items; };
struct GroupList { GP(Group) head; S32 a; S32 b; };
extern "C" {
extern GroupList lbl_803D6D68;
extern ItemList lbl_803D6D7C;
extern char lbl_803831CC[];
void fn_80273898(Item* it, Group* g, const char* s);
int MemFree(int p);
void fn_802733A0(Item* it);
void SList__Remove(ItemList* l, Item* it);
void SList__PushFront(ItemList* l, Item* it);
}
extern "C" void Database__UnloadRecord(int groupKey, int itemKey) {
    Group* g = lbl_803D6D68.head;
    while (g != 0 && groupKey != g->key) g = g->next;
    if (g == 0) return;
    Item* it = g->items.head;
    while (it != 0 && it->key != itemKey) it = it->next;
    if (it == 0) return;
    fn_80273898(it, g, lbl_803831CC);
    if (it->flags & 1) MemFree(it->key);
    fn_802733A0(it);
    SList__Remove(&g->items, it);
    SList__PushFront(&lbl_803D6D7C, it);
}

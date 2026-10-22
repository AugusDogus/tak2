#include "port/types.h"
struct Item { GP(char) def; S32 count; };
struct Inv { GP(char) owner; GP(Item) items[0x6a]; S32 cur; };
// Refill the item in a slot to its definition's maximum; 1 when the slot holds one.
extern "C" int fn_80086580(Inv* v, int slot)
{
    Item* it;
    if (!slot || !(it = v->items[slot])) return 0;
    it->count = *(S32*)(it->def + 0x38);
    return 1;
}

#include "port/types.h"
struct Item { GP(S32) type; S32 count; };
struct Inv { GP(char) owner; GP(Item) items[0x6a]; S32 cur; };
static inline int Next(int i)
{
    unsigned n = i + 1;
    int r = 1;
    if (!(n > 0x69)) r = n;
    return r;
}
// Select the next slot holding a non-empty item (wrapping); returns it or 0.
extern "C" Item* fn_80086448(Inv* v)
{
    int i = Next(v->cur);
    do {
        Item* it = v->items[i];
        if (it && it->count) {
            v->cur = i;
            return v->items[i];
        }
        i = Next(i);
    } while (i != v->cur);
    return 0;
}

#include "port/types.h"
struct Inv { GP(char) owner; GP(char) items[0x6a]; S32 cur; };
// Constructor: owner, empty slots, nothing selected.
extern "C" Inv* fn_80086240(Inv* v, char* owner)
{
    v->owner = owner;
    GP(char)* p = v->items;
    for (int i = 0; i < 0x6a; i++) *p++ = 0;
    v->cur = 0x6a;
    return v;
}

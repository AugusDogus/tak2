#include "port/types.h"
struct Inv { GP(char) owner; GP(GP(S32)) items[0x6a]; S32 cur; };
// Slot holding an item of this type, or 0x6a.
extern "C" int fn_80086538(Inv* v, int type)
{
    int i;
    for (i = 0; i < 0x6a; i++) {
        GP(S32)* it = v->items[i];
        if (it && **it == type) return i;
    }
    return i;
}

#include "port/types.h"
struct Elem { GP(void) h; char pad[0x98]; };
struct Arr { char pad[0x1d8]; GP(Elem) items; S32 count; };
extern "C" {
int EffectHandle__Release(void*);
}
extern "C" void fn_802D86CC(Arr* a)
{
    if (a->items) {
        for (int i = 0; i < a->count; i++) {
            if (a->items[i].h) EffectHandle__Release(a->items[i].h);
        }
        if (a->items) delete[] a->items;
        a->items = 0;
        a->count = 0;
    }
}

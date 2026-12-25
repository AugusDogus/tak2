#include "port/types.h"
struct Arr { char pad[0x168]; GP(GP(void)) items; S32 count; };
extern "C" {
int EffectHandle__Release(void*);
}
extern "C" void fn_802D5C20(Arr* a)
{
    if (a->items) {
        for (int i = 0; i < a->count; i++) {
            if (a->items[i]) EffectHandle__Release(a->items[i]);
        }
        if (a->items) delete[] a->items;
        a->items = 0;
        a->count = 0;
    }
}

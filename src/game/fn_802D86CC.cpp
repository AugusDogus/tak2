#include "port/types.h"
struct Elem { GP(void) h; char pad[0x98]; };
struct Arr { char pad[0x1d8]; GP(Elem) items; S32 count; };
extern "C" {
void fn_8029F9D8(void*);
}
extern "C" void fn_802D86CC(Arr* a)
{
    if (a->items) {
        for (int i = 0; i < a->count; i++) {
            if (a->items[i].h) fn_8029F9D8(a->items[i].h);
        }
        if (a->items) delete[] a->items;
        a->items = 0;
        a->count = 0;
    }
}

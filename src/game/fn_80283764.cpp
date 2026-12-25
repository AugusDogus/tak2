#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
extern "C" {
void Database__FixupPointerArray(T*);
void* dblGetItem(T*, int);
void fn_802838C8(void*);
}
extern "C" int fn_80283764(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    Database__FixupPointerArray(t);
    for (unsigned short i = 0; i < t->count; i++) fn_802838C8(dblGetItem(t, i));
    q->flags &= ~1;
    *a = t;
    *b = (void*)q->f4;
    return 1;
}

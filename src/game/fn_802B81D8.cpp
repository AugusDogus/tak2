#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
struct Owner { char pad[0x48]; GP(void) p48; };
extern "C" {
extern GP(void) lbl_803DAEA8[];
void Database__FixupPointerArray(T*);
void* dblGetItem(T*, int);
void fn_802B82BC(void*, int);
Owner* fn_802B7EE4(void);
}
extern "C" int Database__LoadChunk103(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    Database__FixupPointerArray(t);
    for (unsigned short i = 0; i < t->count; i++) fn_802B82BC(dblGetItem(t, i), 1);
    lbl_803DAEA8[0] = t;
    Owner* o = fn_802B7EE4();
    if (o) o->p48 = t;
    q->flags &= ~1;
    *a = t;
    *b = (void*)q->f4;
    return 1;
}

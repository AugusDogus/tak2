#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
struct Owner { char pad[0x48]; GP(void) p48; };
extern "C" {
extern GP(void) lbl_803DAEA8[];
void fn_80275A18(T*);
void* fn_80275B34(T*, int);
void fn_802B82BC(void*, int);
Owner* fn_802B7EE4(void);
}
extern "C" int fn_802B81D8(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    fn_80275A18(t);
    for (unsigned short i = 0; i < t->count; i++) fn_802B82BC(fn_80275B34(t, i), 1);
    lbl_803DAEA8[0] = t;
    Owner* o = fn_802B7EE4();
    if (o) o->p48 = t;
    q->flags &= ~1;
    *a = t;
    *b = (void*)q->f4;
    return 1;
}

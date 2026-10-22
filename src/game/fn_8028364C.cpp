#include "port/types.h"
struct T { U16 count; U16 flags; };
struct Q { U16 pad; U16 flags; S32 f4; };
extern "C" {
void fn_80275A18(T*);
int fn_80273A7C(Q*);
int fn_80274FA8(int, int, int);
void* fn_80275B34(T*, int);
void fn_802836F4(void*, int);
}
extern "C" int fn_8028364C(T* t, Q* q, GP(void)* a, GP(void)* b)
{
    fn_80275A18(t);
    int h = fn_80274FA8(0x65, fn_80273A7C(q), 0);
    for (unsigned short i = 0; i < t->count; i++) fn_802836F4(fn_80275B34(t, i), h);
    q->flags &= ~1;
    *a = t;
    *b = (void*)q->f4;
    return 1;
}

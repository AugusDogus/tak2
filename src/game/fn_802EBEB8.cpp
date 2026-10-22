#include "port/types.h"
extern "C" void* fn_801BB95C(int n);
extern "C" void* memset(void*, int, unsigned int);
struct O { GP(S32) data; S32 count; S32 cap; S32 grow; S32 clear; S32 f14; S32 a, b, c, d; };
extern "C" O* fn_802EBEB8(O* o) {
    int four = 4; int zero = 0;
    S32* d = (S32*)fn_801BB95C(0x20);
    o->data = d;
    o->count = zero;
    o->cap = four;
    o->grow = four;
    o->clear = 1;
    o->f14 = zero;
    if (d) memset(d, 0, 0x20);
    S32* p = &o->b;
    p[0] = zero;
    o->a = zero;
    p[2] = zero;
    p[1] = zero;
    return o;
}

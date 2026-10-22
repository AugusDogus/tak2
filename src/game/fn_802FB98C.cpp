#include "port/types.h"
struct A2 { GP(S32) data; S32 count, cap, grow, clear, f14; };
struct O { GP(A2) a; S32 n4; S32 p8; GP(A2) b; S32 n10; };
extern "C" O* fn_802FB98C(O* o) {
    int one = 1; int eight = 8; int zero = 0;
    A2* t = new A2;
    t->data = new int[8];
    o->a = t;
    o->n4 = one;
    t->grow = eight;
    t->count = zero;
    t->cap = eight;
    t->clear = zero;
    t->f14 = zero;
    t = new A2;
    t->data = new int[1];
    o->b = t;
    t->count = zero;
    t->cap = one;
    t->grow = one;
    t->clear = zero;
    t->f14 = zero;
    o->n10 = one;
    o->p8 = zero;
    return o;
}

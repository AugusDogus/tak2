#include "port/types.h"
extern "C" int lbl_80407108;
struct S { S32 a, b, c, d; };
struct O { S32 p; S s0; S s1; S s2; S32 g; };
extern "C" O* fn_802DC628(O* o) {
    S* s0 = &o->s0; S* s1 = &o->s1; S* s2 = &o->s2;
    s0->b = 0; o->s0.a = 0; s0->c = 0; s0->d = 0;
    s1->b = 0; o->s1.a = 0; s1->c = 0; s1->d = 0;
s2->b = 0;
o->s2.a = 0;
s2->c = 0;
s2->d = 0;
o->g = lbl_80407108;
    return o;
}

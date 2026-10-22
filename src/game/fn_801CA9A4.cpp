#include "port/types.h"
struct Sub { S32 a, b, c, d; };
struct Obj {
    S32 w0, w4, w8, wc, w10;
    char pad14[0x100];
    Sub s0, s1, s2, s3;                  // +0x114
    S32 w154;
    S32 w158, w15c;
    S32 pad160[2];
    Sub e;                               // +0x168
};
// Sub-record ctor body: (0, 0, 1, 0).
static inline void Init(Sub* s) { s->b = 0; s->a = 0; s->c = 1; s->d = 0; }
// Ctor: five sub-records, zero fields, then the first four sub-records' flag cleared.
extern "C" Obj* fn_801CA9A4(Obj* o)
{
    Sub* p0 = &o->s0; Sub* p1 = &o->s1; Sub* p2 = &o->s2; Sub* p3 = &o->s3; Sub* pe = &o->e;
    Init(p0); Init(p1); Init(p2); Init(p3); Init(pe);
    o->w0 = 0; o->w4 = 0; o->w8 = 0; o->wc = 0; o->w10 = 0; o->w158 = 0; o->w15c = 0;
    p0->c = 0; p1->c = 0; p2->c = 0; p3->c = 0;
    return o;
}

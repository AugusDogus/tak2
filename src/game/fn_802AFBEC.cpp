#include "port/types.h"
struct W5 { S32 w[5]; };
struct R {
    S32 a; S32 b; GP(W5) c; W5 d; U16 fl; S16 x22; U32 x24; U16 x28; char pad[2];
};
struct O { U32 n; char pad[4]; GP(R) r; };
extern "C" int Animation__ApplyRate(void*, int);   // returns the (adjusted) id stored at +0x22
static inline int Adjust(W5* c, int e) { if (!c) return e; return Animation__ApplyRate(c, e); }
extern "C" void fn_802AFBEC(O* o, unsigned mask, int a, int b, W5* c, unsigned d, int e, int f)
{
    R* r = o->r;
    e = Adjust(c, e);
    unsigned bit = 1;
    for (unsigned i = 0; i < o->n; i++, bit <<= 1) {
        if ((bit & mask) && (r[i].a == 0 || r[i].x24 >= d)) {
            if (r[i].a != a || r[i].c != c) {
                r[i].fl = 1;
                r[i].x28 = 0x14;
            }
            r[i].a = a;
            r[i].b = b;
            r[i].x24 = d;
            r[i].c = c;
            r[i].x22 = e;
            r[i].fl &= ~4;
            if (f) {
                if (!(r[i].fl & 2))
                    r[i].fl |= 4;
                r[i].fl |= 2;
            } else
                r[i].fl &= ~2;
            if (c)
                r[i].d = *c;
        }
    }
}

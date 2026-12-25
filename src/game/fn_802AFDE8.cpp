#include "port/types.h"
// PORT 2026-10-06: fn_802B0510 takes 8 arguments; the original leaves flags, c and the (fl^1)&1 test value (1) in r8-r10.
extern "C" { void fn_802B0510(int a, int b, int c, int d, int e, int flags, int idx, int one); void Instance__ApplyAnimation(int a, int b, int c, int d, int e); }
struct S { U16 u0; S16 s2; S16 s4; S16 pad; S32 flags; S32 pc; S32 p10; };
extern "C" void fn_802AFDE8(int a, int b, int c, S* s, int e) {
    int fl = s->flags;
    int t = (fl ^ 1) & 1;
    if (t) {
        if (fl & 2) fn_802B0510(s->p10, b, s->u0, e, s->s2, fl, c, t);
        else if (fl & 0x1000) fn_802B0510(s->p10, b, s->u0, s->s4, 0x7fff, fl, c, t);
        else Instance__ApplyAnimation(s->pc, b, s->u0, c, fl);
    }
}

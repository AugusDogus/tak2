#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct E { char pad[2]; unsigned char out; unsigned char b3; char pad1[3]; unsigned char flags; char pad2[0x20]; };
struct O { char pad[4]; unsigned char count; char pad1; E e[1]; };
extern "C" int fn_802B2174(void);
static inline int Min(int a, int b) { if (a < b) return a; return b; }
extern "C" void fn_802B8410(O* o)
{
    int m = Min(fn_802B2174(), o->count);
    int k = 0;
    if (m > 1) {
        if (o->count > 1) {
            E* it = &o->e[1];
            switch (it->b3) {
            case 2: break;
            case 1: if (it->flags & 3) break;
            default: m = 1; break;
            }
        }
        if (m > 1) o->e[0].flags |= 0x80;
    }
    E* e = o->e;
    for (int i = 0; i < o->count; i++, e++) {
        if (i == 0) { switch (e->flags & 3) { case 0: e->out = 3; break; case 1: e->out = 3; break; case 2: e->out = 4; break; default: e->out = 3; break; } } else if (k == 0) { switch (e->flags & 3) { case 0: e->out = 3; break; case 1: e->out = 2; break; case 2: e->out = 5; break;  default: e->out = 3; break; } } else { switch (e->flags & 3) { case 0: e->out = 3; break; case 1: e->out = 3; break; case 2: e->out = 4; break; default: e->out = 3; break; } }
        k++;
        if (k == m) {
            k = 0;
            m = 1;
        }
    }
}

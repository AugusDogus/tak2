#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct E { char pad[2]; unsigned char out; unsigned char b3; char pad1[3]; unsigned char flags; char pad2[0x20]; };
struct O { char pad[4]; unsigned char count; char pad1; E e[1]; };
extern "C" int fn_802B2174(void);
extern "C" void fn_802B8410(O* o)
{
    int n = fn_802B2174();
    int c = o->count;
    int m = c;
    if (n < c) m = n;
    int k = 0;
    if (m > 1) {
        if ((unsigned)c > 1) {
            E* it = &o->e[1];
            int b3 = it->b3;
            if (b3 == 1) {
                if (!(it->flags & 3)) m = 1;
            } else if (b3 != 2) {
                m = 1;
            }
        }
        if (m > 1) o->e[0].flags |= 0x80;
    }
    E* e = o->e;
    for (int i = 0; i < o->count; i++) {
        int sel = e->flags & 3;
        if (i != 0 && k == 0) {
            if (sel == 1) e->out = 2;
            else if (sel == 2) e->out = 5;
            else e->out = 3;
        } else {
            if (sel == 2) e->out = 4;
            else e->out = 3;
        }
        k++;
        if (k == m) {
            k = 0;
            m = 1;
        }
        e++;
    }
}

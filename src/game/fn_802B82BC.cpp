#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct E { char pad[2]; unsigned char out; unsigned char b3; char pad1[3]; unsigned char flags; char pad2[0x20]; };
struct O { char pad[4]; unsigned char count; char pad1[4]; unsigned char b9; GP(E) dummy; };
struct P { char pad[4]; unsigned char count; char pad1; E e[1]; };
extern "C" {
void fn_802B8560(void*);
void fn_802B8410(void*);
int fn_802B2174(void);
}
extern "C" void fn_802B82BC(P* o, int flag)
{
    if (flag) fn_802B8560(o);
    if (!o->count) return;
    if (((unsigned char*)o)[9]) {
        fn_802B8410(o);
        return;
    }
    int n = fn_802B2174();
    int A = 1;
    int B = 1;
    E* e = o->e;
    for (int i = 0; i < o->count; ) {
        e->b3 = 1;
        e->flags |= 0x80;
        int fl = e->flags;
        if (fl & 2) {
            if (A == 0 && B != 0) e->out = 5;
            else e->out = 4;
        } else if (fl & 1) {
            if (A == 0 && B != 0) {
                e->out = 2;
                e->b3 = 2;
            } else {
                e->out = 3;
            }
        } else {
            if (A != 0) {
                if (B != 0) e->out = 3;
                else e->out = 1;
            } else {
                if (B != 0) e->out = 2;
                else e->out = 1;
            }
        }
        i++;
        if (i == n) {
            A = 0;
            B = 1;
            n = i + 1;
        } else {
            B = 0;
        }
        e++;
    }
}

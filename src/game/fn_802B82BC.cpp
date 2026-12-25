#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct E { char pad[2]; unsigned char out; unsigned char b3; char pad1[3]; unsigned char flags; char pad2[0x20]; };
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
    int first = 1;                       // still in the first group
    int start = 1;                       // at the start of a group
    E* e = o->e;
    for (int i = 0; i < o->count; i++, e++) {
        e->b3 = 1;
        e->flags |= 0x80;
        if (e->flags & 2) {
            if (first || !start) e->out = 4;
            else e->out = 5;
        } else if (e->flags & 1) {
            if (first && start) e->out = 3;
            else if (!first && start) {
                e->out = 2;
                e->b3 = 2;
            } else if (first && !start) e->out = 3;
            else e->out = 3;
        } else {
            if (first && start) {
                if (e->flags & 4) e->out = 3;
                else e->out = 3;
            } else if (first && !start) e->out = 1;
            else if (!first && start) e->out = 2;
            else e->out = 1;
        }
        int next = i + 1;
        if (next == n) {
            first = 0;
            start = 1;
            n = next + 1;
        } else {
            start = 0;
        }
    }
}

#include "port/types.h"
struct N { char pad[0x188]; GP(N) next; S32 pad2; S32 flag; };
extern "C" {
extern GP(N) lbl_80406380;
extern GP(N) lbl_80406384;
}
extern "C" void fn_802D2C3C(N* n)
{
    if (!n->flag) return;
    N* h = lbl_80406380;
    if (h == n) {
        if (lbl_80406384 == n) {
            lbl_80406384 = 0;
            lbl_80406380 = 0;
        } else {
            lbl_80406380 = n->next;
        }
        return;
    }
    N* p = h;
    for (;;) {
        if (p->next == n) break;
        p = p->next;
        if (!p) return;
    }
    if (lbl_80406384 == n) lbl_80406384 = p;
    p->next = n->next;
}

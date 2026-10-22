#include "port/types.h"
struct P {
    char pad0[2]; U16 fl; char pad1[4]; F32 f8; F32 fc; F32 f10; F32 f14; F32 f18; F32 f1c; F32 f20; F32 f24; GP(P) next;
};
struct G { char pad[0xc]; GP(P) head; char pad2[0x1c - 0x10]; GP(GP(P)) arr; S32 n; };
extern "C" {
extern G lbl_803D6E88;
extern F32 lbl_80405654;
extern const F32 lbl_803839AC[];
void fn_80287A88(P*);
void fn_80287864(P*);
}
extern "C" void fn_802878B4(void)
{
    G* g = &lbl_803D6E88;
    P* p = g->head;
    if (p) {
        g->n = 0;
        do {
            g->arr[g->n] = p;
            g->n++;
            p->fl |= 1;
            p = p->next;
        } while (p);
        for (int i = 0; i < lbl_803D6E88.n; i++) {
            P* q = lbl_803D6E88.arr[i];
            if (!(q->fl & 1))
                continue;
            int die = 0;
            if (q->fl & 2)
                q->f14 = q->f18 * lbl_80405654 + q->f14;
            if (q->fl & 8) {
                q->fc = q->f10 * lbl_80405654 + q->fc;
                if (!(q->fc > lbl_803839AC[0]))
                    q->fl |= 0x20;
            }
            if (q->fl & 4) {
                q->f1c = q->f20 * lbl_80405654 + q->f1c;
                if (!(q->f1c > lbl_803839AC[0]))
                    q->fl &= 0xfffb;
            }
            if (q->f24 != lbl_803839AC[0]) {
                q->f24 = q->f24 - lbl_80405654;
                if (!(q->f24 > lbl_803839AC[0])) {
                    q->f24 = lbl_803839AC[0];
                    if ((q->fl & 0x10) && q->f10 != lbl_803839AC[0])
                        q->fl |= 8;
                    else
                        die = 1;
                }
            }
            fn_80287A88(q);
            if (!(q->f8 > lbl_803839AC[0]) && (q->fl & 0x20))
                die = 1;
            if (die)
                fn_80287864(q);
        }
    }
}

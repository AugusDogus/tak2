#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; };
struct Lst { GP(Nd) head; GP(Nd) tail; S32 own; S32 count; GP(Nd) freeh; };
struct G { char pad[0x28]; GP(Lst) l; };
struct M { char pad[4]; GP(M) next; };
extern "C" {
extern F32 lbl_803D5278[];
extern const F32 lbl_80384034[];
extern G lbl_803D7078;
extern GP(M) lbl_803D7084[];
int fn_802A1D20(Nd*, float);
void SwooshGenerator__Destroy(void*, int);
void fn_802A2C8C(M*, float);
}
extern "C" void fn_802A1544(void)
{
    float t = lbl_803D5278[0];
    if (t != lbl_80384034[0]) {
        Nd* n = lbl_803D7078.l->head;
        if (n) {
            int z = 0;
            do {
                Nd* cur = n;
                n = cur->next;
                if (fn_802A1D20(cur, t) == 0) {
                    Lst* l = lbl_803D7078.l;
                    if (l->head == cur)
                        l->head = cur->next;
                    else
                        cur->prev->next = cur->next;
                    if (l->tail == cur)
                        l->tail = cur->prev;
                    else
                        cur->next->prev = cur->prev;
                    cur->prev = (Nd*)z;
                    cur->next = (Nd*)z;
                    l->count--;
                    if (cur) {
                        SwooshGenerator__Destroy(cur, 2);
                        cur->prev = l->freeh;
                        l->freeh = cur;
                    }
                }
            } while (n);
        }
        M* m = lbl_803D7084[0];
        if (m) {
            do {
                fn_802A2C8C(m, t);
                m = m->next;
            } while (m);
        }
    }
}

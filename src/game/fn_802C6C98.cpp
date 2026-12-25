#include "port/types.h"
struct Nd { GP(Nd) prev; GP(Nd) next; F32 t; F32 v; };
struct O { char pad[0x20]; GP(Nd) head; };
extern "C" {
extern F32 lbl_80384FA0[];
Nd* fn_802C6838(Nd*, float, float);
}
extern "C" Nd* UiAnimator__FindOrInsertKey(O* o, float f)
{
    if (!o->head) o->head = fn_802C6838(new Nd, f, lbl_80384FA0[0]);
    Nd* n = o->head;
    {
        while (n->t != f) {
            if (n->t > f) {
                Nd* m = fn_802C6838(new Nd, f, lbl_80384FA0[0]);
                if (m) {
                    Nd* p = n->prev;
                    m->next = n;
                    m->prev = p;
                    if (n->prev) n->prev->next = m;
                    n->prev = m;
                    if (!m->prev) o->head = m;
                    return m;
                }
            } else {
                if (!n->next) {
                    Nd* m = fn_802C6838(new Nd, f, lbl_80384FA0[0]);
                    n->next = m;
                    if (m) m->prev = n;
                }
            }
            n = n->next;
        }
    }
    return n;
}

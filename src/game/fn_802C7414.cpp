#include "port/types.h"
struct N { GP(N) prev; GP(N) next; F32 t; };
struct O { char pad[4]; F32 f4; char pad1[0xc]; GP(N) cur; GP(N) nxt; char pad2[4]; GP(N) head; };
extern "C" void fn_802C7414(O* o, float f)
{
    o->f4 = f;
    if (!o->cur) {
        o->cur = o->head;
        if (!o->head) return;
    }
    N* n = o->cur;
    if (n->t > f) {
        if (n->prev) {
            N* m = n;
            do {
                N* p = m->prev;
                o->cur = p;
                if (!p->prev) break;
                m = p;
            } while (m->t > f);
        }
        N* c = o->cur;
        o->nxt = c;
        N* nx = c->next;
        if (!nx) return;
        if (c->t > f) return;
        o->nxt = nx;
    } else {
        if (n->next && n->t < f) {
            do {
                n = o->cur->next;
                o->cur = n;
                if (!n->next) break;
            } while (n->t < f);
        }
        N* c = o->cur;
        o->nxt = c->next;
        if (c->next) return;
        o->nxt = c;
    }
}

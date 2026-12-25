#include "port/types.h"
struct N { GP(N) prev; GP(N) next; F32 t; };
struct O { char pad[4]; F32 f4; char pad1[0xc]; GP(N) cur; GP(N) nxt; char pad2[4]; GP(N) head; };
extern "C" void fn_802C7414(O* o, float f)
{
    o->f4 = f;
    if (!o->cur) {
        o->cur = o->head;
        if (!o->cur) return;
    }
    if (o->cur->t > f) {
        while (o->cur->prev && o->cur->t > f) o->cur = o->cur->prev;
        o->nxt = o->cur;
        if (o->cur->next && !(o->cur->t > f)) o->nxt = o->cur->next;
    } else {
        while (o->cur->next && o->cur->t < f) o->cur = o->cur->next;
        o->nxt = o->cur->next;
        if (!o->nxt) o->nxt = o->cur;
    }
}

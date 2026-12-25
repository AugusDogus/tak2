#include "port/types.h"
extern "C" void SoundChannel__Destroy(void* p, int a);
struct N { char pad[0x28]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { char pad[0x54]; L l; };
extern "C" void SoundChannel__Release(O* o, N* n) {
    L* l = &o->l;
    if (l->head == n) l->head = n->next;
    else n->prev->next = n->next;
    if (l->tail == n) l->tail = n->prev;
    else n->next->prev = n->prev;
    if (l->flag) { if (n) SoundChannel__Destroy(n, 3); }
    else { n->prev = 0; n->next = 0; }
    l->count = l->count - 1;
}

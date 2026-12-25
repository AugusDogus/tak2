#include "port/types.h"
struct N { GP(N) next; GP(N) prev; GP(void) p8; };
struct L { GP(N) head; GP(N) tail; S32 a8; S32 count; };
struct O { char pad[0x4ec]; L l1; L l2; };
extern "C" void MIXReleaseChannel(void*);
extern "C" void AXFreeVoice(void*);
extern "C" void SoundDriver__ReleaseAxVoice(O* o, N* n) {
    void* p = n->p8;
    if (p) {
        MIXReleaseChannel(p);
        AXFreeVoice(p);
        n->p8 = 0;
    }
    L* a = &o->l1;
    if (a->head == n) a->head = n->next;
    else n->prev->next = n->next;
    if (a->tail == n) a->tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    a->count = a->count - 1;
    L* b = &o->l2;
    if (!b->head) {
        b->tail = n;
        b->head = n;
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = b->head;
        n->prev = 0;
        b->head->prev = n;
        b->head = n;
    }
    b->count = b->count + 1;
}

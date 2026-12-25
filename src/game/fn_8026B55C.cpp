#include "port/types.h"
extern "C" { extern char lbl_80382710[]; void SoundChannel__Destroy(void* p, int a); void fn_80262D78(void* o, int a); }
struct N { char pad[0x28]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O { char pad[0x50]; GP(char) vt; L l; };
extern "C" void SoundStream__DestroyWithChannels(O* o, int a) {
    L* l = &o->l;
    o->vt = lbl_80382710;
    if (l->flag) {
        if (l->head) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) { if (n) SoundChannel__Destroy(n, 3); }
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    fn_80262D78(o, a);
}

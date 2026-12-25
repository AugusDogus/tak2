#include "port/types.h"
struct NB { char pad[0x28]; virtual ~NB(); };
struct N : NB { char pad2[0x60 - 0x2c]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O {
    char pad[0x3c];
    GP(void) vp;
    char pad2[0xd0 - 0x40];
    char sub[0x1f4 - 0xd0];
    L l;
};
extern "C" {
extern char lbl_80382290[];
void SfxEnvPlayer__ClearEmitters(O*);
void fn_80264D64(void*, int);
void fn_802640AC(O*, int);
}
extern "C" void SfxEnvPlayer__Destroy(O* o, int a) {
    o->vp = lbl_80382290;
    SfxEnvPlayer__ClearEmitters(o);
    L* l = &o->l;
    if (l->flag) {
        if (l->head) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) { if (n) delete n; }
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    fn_80264D64(o->sub, 2);
    fn_802640AC(o, a);
}

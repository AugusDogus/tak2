#include "port/types.h"
struct N { char pad[0x4c]; GP(N) prev; GP(N) next; virtual ~N(); };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O {
    char pad[4];
    char name[0x44];
    L l;
    S32 i58, i5c, i60;
    GP(void) vp;
};
extern "C" {
extern char lbl_80381EB8[];
extern char lbl_80382618[];
void DebugPrintf(char*, ...);
}
extern "C" void SoundGroup__Destroy(O* o, int a) {
    o->vp = lbl_80382618;
    DebugPrintf(lbl_80381EB8, o->name, o->i5c, o->i58, o->i60);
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
    if (a & 1) delete o;
}

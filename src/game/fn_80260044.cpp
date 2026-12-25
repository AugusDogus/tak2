#include "port/types.h"
extern "C" { extern char lbl_80382250[]; extern char lbl_80382318[]; void fn_8026012C(void* o); }
struct N { char pad[0x64]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
extern "C" void StreamQueue__Destroy(char* o, int a) {
    *(GP(char)*)(o + 0xb0) = lbl_80382250;
    fn_8026012C(o);
    L* l = (L*)(o + 0xa0);
    if (l->flag) {
        if (*(GP(N)*)(o + 0xa0)) {
            do {
                N* n = l->head;
                l->head = n->next;
                if (l->tail == n) l->tail = n->prev;
                else n->next->prev = n->prev;
                if (l->flag) delete n;
                else { n->prev = 0; n->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    char* vt = lbl_80382318;
    *(GP(char)*)(o + 0x70) = vt;
    *(GP(char)*)(o + 0x5c) = vt;
    if (a & 1) delete o;
}

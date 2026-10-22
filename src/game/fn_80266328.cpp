#include "port/types.h"
struct NB { char pad[0x28]; virtual ~NB(); };
struct N : NB { char pad2[0x60 - 0x2c]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O {
    char pad[0xb0];
    GP(void) pb0;
    char pad1[4];
    GP(void) pb8;
    S32 ibc;
    S32 ic0;
    F32 fc4;
    char pad2[0xd0 - 0xc8];
    char subd0[4];
    char pad3[0x17c - 0xd4];
    GP(void) p17c;
    S32 i180;
    char q184[4 * 0x1c];
    char pad4[0x1f4 - 0x1f4];
    L l;
};
extern "C" {
void fn_802C46E0(void*, int);
void fn_80267030(O*, char*);
void fn_801BBA44(void*);
void fn_80266C28(O*, int, float);
void fn_80264DBC(char*);
}
extern "C" void fn_80266328(O* o) {
    if (o->p17c) fn_802C46E0(o->p17c, 3);
    int z = 0;
    char* sub = o->subd0;
    o->i180 = z;
    char* q = o->q184;
    o->p17c = 0;
    int n = 4;
    do {
        fn_80267030(o, q);
        q += 0x1c;
    } while (--n);
    L* l = &o->l;
    if (l->head) {
        do {
            N* x = l->head;
            l->head = x->next;
            if (l->tail == x) l->tail = x->prev;
            else x->next->prev = x->prev;
            if (l->flag) { if (x) delete x; }
            else { x->prev = 0; x->next = 0; }
            l->count = l->count - 1;
        } while (l->head);
    }
    if (o->pb0) fn_802C46E0(o->pb0, 3);
    void* t = o->pb8;
    int zz = 0;
    o->pb0 = (void*)zz;
    if (t) fn_801BBA44(t);
    o->ibc = zz;
    o->pb8 = 0;
    fn_80266C28(o, o->ic0, o->fc4);
    fn_80264DBC(sub);
}

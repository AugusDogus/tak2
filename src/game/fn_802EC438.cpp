#include "port/types.h"
struct N { char pad[0x3c]; char sub3c[4]; GP(N) prev; GP(N) next; };
struct L { GP(N) head; GP(N) tail; S32 flag; S32 count; };
struct O {
    char pad[8];
    GP(void) vp8;
    S32 ic;
    GP(void) p10;
    GP(void) p14;
    char pad2[0x1c - 0x18];
    char arr1c[0x44 - 0x1c];
    L l;
};
extern "C" {
extern char lbl_8038B200[];
extern char lbl_8038B220[];
void fn_8029FA4C(int);
void fn_801BAC74(void*);
void fn_801BBA44(void*);
void fn_802EC928(O*);
void fn_802EE140(void*, int);
void __builtin_delete(void*);
}
extern "C" void fn_802EC438(O* o, int a) {
    o->vp8 = lbl_8038B200;
    if (o->ic) fn_8029FA4C(0x45);
    if (o->p10) fn_801BAC74(o->p10);
    if (o->p14) { fn_801BBA44(o->p14); o->p14 = 0; }
    L* l = &o->l;
    fn_802EC928(o);
    char* base = (char*)l;
    char* s = o->arr1c;
    if (l->flag) {
        if (o->l.head) {
            do {
                N* x = l->head;
                l->head = x->next;
                if (l->tail == x) l->tail = x->prev;
                else x->next->prev = x->prev;
                if (l->flag) {
                    if (x) {
                        fn_802EE140(x->sub3c, 2);
                        __builtin_delete(x);
                    }
                } else { x->prev = 0; x->next = 0; }
                l->count = l->count - 1;
            } while (l->head);
        }
    }
    if (s) {
        char* e = base;
        if (s != e) {
            do {
                e = e - 4;
                fn_802EE140(e, 0);
            } while (s != e);
        }
    }
    o->vp8 = lbl_8038B220;
    if (a & 1) __builtin_delete(o);
}

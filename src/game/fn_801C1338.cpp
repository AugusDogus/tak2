// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
typedef struct SNode { char pad[0x3C]; GP(SNode) next; GP(SNode) prev; } SNode;
typedef struct SList { GP(SNode) head; GP(SNode) tail; S32 owns; S32 count; } SList;
typedef struct SStat { char pad[0x34]; F32 lo; F32 span; char pad2[0x48 - 0x3C]; S32 v; } SStat;
void * fn_801C0FE0(void *);
void fn_801C1024(void *, int);
void Heap_Delete(void *);
void fn_801C146C(SStat *);
extern F32 lbl_8037A328[];
extern F32 lbl_8037A32C[];
extern SList lbl_803D4A40[];
extern char lbl_803D4A50[];
extern SStat gTime[];

void Sound__ConstructOrDestroyStatics(int arg0, unsigned int arg1) {
    SList *l;
    SList *l2;
    SNode *n;
    int o;
    if (arg1 == 0xFFFF) {
        if (arg0 != 0) {
            l2 = lbl_803D4A40;
            l2->tail = 0;
            lbl_803D4A40[0].head = 0;
            l2->owns = 1;
            l2->count = 0;
            fn_801C0FE0(lbl_803D4A50);
            gTime[0].v = 100;
            gTime[0].lo = lbl_8037A328[0];
            gTime[0].span = lbl_8037A32C[0] - lbl_8037A328[0];
            fn_801C146C(gTime);
            return;
        }
        fn_801C1024(lbl_803D4A50, 2);
        l = lbl_803D4A40;
        if (l->owns != 0 && lbl_803D4A40[0].head != 0) {
            while (l->head != 0) {
                n = l->head;
                l->head = n->next;
                if (l->tail == n) {
                    l->tail = n->prev;
                } else {
                    n->next->prev = n->prev;
                }
                o = l->owns;
                if (o != 0) {
                    Heap_Delete(n);
                } else {
                    n->prev = (SNode *)o;
                    n->next = (SNode *)o;
                }
                l->count = l->count - 1;
            }
        }
    }
}
}

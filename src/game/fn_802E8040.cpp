// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000010=0,0x92000000=0x92100000,0x92000004=0x92100000,0x9210000c=0,0x92100008=0
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802E8700(void *, char *);
void fn_801BAC74(void *);

typedef struct Node {
    char pad[8];
    GP(Node) prev;
    GP(Node) next;
} Node;

typedef struct {
    GP(Node) head;
    GP(Node) tail;
    char pad[12 - 8];
    S32 count;
    GP(char) w16;
} Self;

void fn_802E8040(Self *self) {
    char *obj;
    Node *node;

    while ((obj = self->w16) != 0) {
        fn_802E8700(self, obj);
    }
    node = self->head;
    if (node != 0) {
        Node *nil = 0;
        do {
            if (self->head == node) {
                self->head = node->next;
            } else {
                node->prev->next = node->next;
            }
            if (self->tail == node) {
                self->tail = node->prev;
            } else {
                node->next->prev = node->prev;
            }
            node->prev = nil;
            node->next = nil;
            self->count--;
            fn_801BAC74(node);
            node = self->head;
        } while (node != 0);
    }
}
}

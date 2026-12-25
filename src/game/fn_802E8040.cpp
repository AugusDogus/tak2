// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
void fn_802E8700(void *, char *);
int MemFree(void *);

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

void Render__DestroyAllObjects(Self *self) {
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
            MemFree(node);
            node = self->head;
        } while (node != 0);
    }
}
}

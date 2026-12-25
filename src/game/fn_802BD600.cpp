#include "port/types.h"
struct Node { char pad[0x400]; GP(Node) next; GP(Node) prev; char pad2[0x704]; S32 busy; };
struct List { GP(Node) head; GP(Node) tail; S32 flag; S32 count; };
extern "C" {
void TevMaterial__Bind(List*, int);
void Heap_Delete(void*);
}
extern "C" void TevMaterialCache__Clear(List* l)
{
    TevMaterial__Bind(l, 0xf);
    Node* n = l->head;
    while (n) {
        if (n->busy) {
            n = n->next;
            continue;
        }
        Node* cur = n;
        n = cur->next;
        if (l->head == cur) l->head = cur->next; else cur->prev->next = cur->next;
        if (l->tail == cur) l->tail = cur->prev; else cur->next->prev = cur->prev;
        if (l->flag) Heap_Delete(cur);
        else {
            cur->prev = 0;
            cur->next = 0;
        }
        l->count--;
    }
}

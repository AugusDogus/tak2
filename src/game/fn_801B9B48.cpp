#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct LH { GP(char) head; GP(char) tail; S32 pad; S32 count; };
extern "C" LH lbl_803D40B4;
struct Node { char pad[0x20]; GP(Node) prev; GP(Node) next; };
extern "C" void DvdFile__Destroy(Node* n) {
    if (n) {
        LH* l = &lbl_803D40B4;
        if (l->head == (char*)n) l->head = (char*)n->next;
        else n->prev->next = n->next;
        if (l->tail == (char*)n) l->tail = (char*)n->prev;
        else n->next->prev = n->prev;
        n->prev = 0;
        n->next = 0;
        l->count = l->count - 1;
        delete n;
    }
}

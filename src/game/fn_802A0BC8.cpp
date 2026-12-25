#include "port/types.h"
struct Node { GP(Node) prev; GP(Node) next; S32 pad; S32 key; };
struct List { GP(Node) head; GP(Node) tail; S32 pad; S32 count; GP(Node) free; };
struct Pools { char pad[0x28]; GP(List) list; };
extern "C" {
extern Pools lbl_803D7078;
int fn_8028D2FC(int);
void SwooshGenerator__Destroy(void*, int);
}
extern "C" void SwooshStreak__KillLibraryStreaks(int filter)
{
    int key = -1;
    if (filter) {
        key = fn_8028D2FC(filter);
        if (key == 0x14) return;
    }
    Node* n = lbl_803D7078.list->head;
    if (!n) return;
    do {
        Node* cur = n;
        n = n->next;
        if (!filter || cur->key == key) {
            List* l = lbl_803D7078.list;
            if (l->head == cur) l->head = cur->next; else cur->prev->next = cur->next;
            if (l->tail == cur) l->tail = cur->prev; else cur->next->prev = cur->prev;
            cur->prev = 0;
            cur->next = 0;
            l->count--;
            if (cur) {
                SwooshGenerator__Destroy(cur, 2);
                cur->prev = (Node*)l->free;
                l->free = cur;
            }
        }
    } while (n);
}

#include "port/types.h"
struct Nd { GP(Nd) next; GP(Nd) prev; U32 flags; char pad[8]; U16 pri; };
struct IL { GP(Nd) head; GP(Nd) tail; S32 a, b; };
struct M { char pad[0x18]; IL list; };
extern "C" {
void IntrusiveList__Remove(IL*, Nd*);
void IntrusiveList__PushFront(IL*, Nd*);
void IntrusiveList__InsertBefore(IL*, Nd*, Nd*);
extern M lbl_803D6F84;
}
extern "C" void fn_8029FB80(void)
{
    Nd* n = lbl_803D6F84.list.head;
    while (n) {
        Nd* c = n;
        n = n->next;
        if (c->flags & 0x40) {
            IntrusiveList__Remove(&lbl_803D6F84.list, c);
            IntrusiveList__PushFront(&lbl_803D6F84.list, c);
        } else {
            while (1) {
                Nd* p = c->prev;
                if (p && !(p->flags & 0x40) && c->pri < p->pri)
                    IntrusiveList__InsertBefore(&lbl_803D6F84.list, p, c);
                else break;
            }
        }
    }
}

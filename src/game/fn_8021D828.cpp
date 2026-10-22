#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "game/vtab.h"
struct Item { GP(void) key; char pad[0x10]; GP(Item) next; };
struct Node { GP(Item) it; char pad[0x1c]; GP(Node) parent; S32 z24; GP(Node) prev; char pad2[4]; S32 f30; };
struct Host { GP(Node) h14; };
struct Obj { U32 mask; char pad[0x2c]; VS6(a) virtual void S6(); virtual void S7(); };
struct Root { char pad[0x14]; GP(Node) head; };
extern "C" {
extern U32 lbl_803C5C7C[];
void fn_801BCD70(int);
void fn_801BCE44(int);
Node* fn_8021EC98(Obj*, void*, int);
}
extern "C" void fn_8021D828(char* a, Root* b, int c, Obj* d, GP(Item)* f, Item* e)
{
    fn_801BCD70(4);
    bool cond = ((d->mask & lbl_803C5C7C[1]) ^ lbl_803C5C7C[0]) == 0;
    if (cond)
        d->S6();
    char* n = a + 0x38;
    Item* p = e;
    char* m = a + 0x1088;
    if (p) {
        do {
            Node* x = fn_8021EC98(d, p->key, c);
            if (x) {
                Node* h = b->head;
                x->parent = (Node*)b;
                x->prev = h;
                x->z24 = 0;
                x->f30 = 1;
                b->head = x;
            }
            if (p)
                p = p->next;
            else
                p = *f;
        } while (p);
    }
    Node* x = fn_8021EC98(d, m, c);
    if (x) {
        Node* h = b->head;
        x->f30 = 1;
        x->z24 = 0;
        x->prev = h;
        x->parent = (Node*)b;
        b->head = x;
    }
    x = fn_8021EC98(d, n, c);
    if (x) {
        Node* h = b->head;
        x->f30 = 1;
        x->z24 = 0;
        x->prev = h;
        x->parent = (Node*)b;
        b->head = x;
    }
    if (cond)
        d->S7();
    fn_801BCE44(4);
}

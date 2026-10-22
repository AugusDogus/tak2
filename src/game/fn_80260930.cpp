#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
extern "C" void* __builtin_new(unsigned);struct P { char pad[0x60]; VS8(a) VS2(b) virtual int S10(char*); };
struct Node {
    S32 id; char name[0x44]; S32 z48; F32 fa; S32 i0; F32 fb; S32 i1, i2, i3; GP(Node) prev; GP(Node) next;
};
struct L { GP(Node) head; GP(Node) tail; S32 pad3; S32 count; };
struct Self {
    GP(P) p; S32 f4; char name[0x78]; S32 f80; char pad[8]; S32 f8c; char pad2[0x10];
    L l;
};
extern "C" {
void fn_80190DEC(char*, char*);
int fn_80190E70(char*);
void fn_80260AC8(Self*, char*, char*);
}
extern "C" int fn_80260930(float a, float b, Self* s, char* name, int i0, int i1, int i2, int i3, int id)
{
    if (!name || !*name)
        return 0;
    Node* n = (Node*)__builtin_new(0x6c);
    if (!n)
        return 0;
    n->id = id;
    char* nm;
    if (s->f4 == 0) {
        nm = n->name;
        fn_80190DEC(nm, name);
    } else {
        nm = n->name;
        fn_80190DEC(nm, s->name);
        int len = fn_80190E70(nm);
        fn_80260AC8(s, name, (char*)n + (len + 4));
    }
    int zero = 0;
    n->i0 = i0;
    n->fb = b;
    n->fa = a;
    n->i1 = i1;
    n->i2 = i2;
    n->i3 = i3;
    n->z48 = zero;
    if (!s->p->S10(nm)) {
        delete n;
        return 0;
    }
    L* l = &s->l;
    int c = (s->f80 != 0) + l->count;
    if (c == 0)
        s->f8c = zero;
    if (!l->head) {
        l->tail = n;
        l->head = n;
        n->next = (Node*)zero;
        n->prev = (Node*)zero;
    } else {
        n->next = (Node*)zero;
        *(GP(Node)*)((char*)n + 0x64) = l->tail;
        l->tail->next = n;
        l->tail = n;
    }
    l->count++;
    return 1;
}

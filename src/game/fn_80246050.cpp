// ppcdiff-run: PPC_ARGS=a2=0x92000000,a3=5,a4=7 PPC_POKE=0x92000014=0x92000100,0x92000114=5,0x92000118=7,0x92000128=0x92000200,0x92000214=1,0x92000218=7,0x92000228=0x92000300,0x92000314=7,0x92000318=5,0x92000328=0x92000400,0x92000414=5,0x92000418=7,0x92000428=0   // 4-node list (+0x28 next): match, other, swapped pair, match
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a3=0
#include "port/types.h"
extern "C" { extern char lbl_80344EA0[], lbl_8037FE78[]; }
// Bump allocator. Every block starts with a BlockHead; blocks are given back in any order.
struct BlockHead { GP(void) arena; S32 prev; S32 top, end; };
struct Arena {
    GP(char) base;
    S32 p4, p8;
    S32 used;
    S32 last;
    void Free(BlockHead* b)
    {
        if (b->end == used) {
            last = b->prev;
            if (last == -1) used = 0;
            else {
                BlockHead* p = (BlockHead*)(base + last);
                used = p->end;
                p->top = used;
            }
        } else {
            ((BlockHead*)(base + b->top))->prev = b->prev;
            if (b->prev != -1) ((BlockHead*)(base + b->prev))->top = b->top;
        }
    }
};
// Block with a virtual destructor (first virtual)
struct VBlock { BlockHead head; virtual ~VBlock(); };
inline void Release(void* p)
{
    if (p) {
        VBlock* v = (VBlock*)p;
        if (v->head.arena) {
            v->~VBlock();
            ((Arena*)(void*)v->head.arena)->Free(&v->head);
        } else
            delete v;
    }
}
struct ItemBase {
    BlockHead head;
    GP(char) vt;
    ItemBase(Arena* a) { vt = lbl_80344EA0; head.arena = a; }
    ~ItemBase() { vt = lbl_80344EA0; }
};
struct Touch { char pad[0x28]; GP(Touch) next; S32 f2c; S32 owned; };
// Contact of two bodies with its touching features; contacts are chained through `chain`.
struct Contact : ItemBase {
    S32 k1, k2;
    GP(Touch) touches;
    S32 f20, f24;
    GP(Contact) next;
    GP(Contact) chain;
    S32 owned;
    Contact(Arena* a) : ItemBase(a)
    {
        vt = lbl_8037FE78;
        k1 = 0;
        k2 = 0;
        touches = 0;
        f20 = 0;
        f24 = 0;
        next = 0;
        owned = 0;
    }
    void SetChain(Contact* c) { chain = c; }
    Contact* Chain() const { return chain; }
    void Clear()
    {
        while (touches) {
            Touch* t = touches;
            if (t->owned) {
                touches = t->next;
                Release(t);
            } else
                touches = t->next;
        }
    }
    ~Contact()
    {
        vt = lbl_8037FE78;
        Clear();
    }
};
struct H { char pad[0x14]; GP(Contact) first; };
// Chains all contacts of the pair (a, b) and returns the first.
extern "C" Contact* fn_80246050(int unused, H* h, int a, int b)
{
    Contact first(0);
    first.SetChain(0);
    Contact* last = &first;
    for (Contact* n = h->first; n; n = n->next) {
        if (a == n->k1 && b == n->k2) {
            n->chain = 0;
            last->chain = n;
            last = n;
        }
    }
    return first.Chain();
}

#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=1
#include "game/vtab.h"
struct Kind { S32 id, mask; };
struct Flag { S32 bits; };
extern "C" { extern const Kind lbl_803C5CFC[]; extern const Flag lbl_8040706C; }
struct Actor {
    S32 type;
    char pad[0x30 - 4];
    VS8(a) VS8(b) VS8(c) VS5(d) virtual int Test(struct Rope* o);   // slot 29
    int Is(const Kind& k) const { return (type & k.mask) == k.id; }
};
struct Touch { char pad[0x14]; S32 a, b; char pad2[0xc]; GP(Touch) next; };   // +0x14, +0x18, next at +0x28
struct Pair { char pad[0x14]; GP(struct Rope) a; GP(struct Rope) b; GP(Touch) first; };
struct IdList { S32 f0, count, cap; GP(S32) ids; };
struct Rope { char pad[0x588]; IdList hits; char pad2[0x630 - 0x598]; S32 mode; };
// Adds the ids of the touches of the pair that belong to the other side to the small list at +0x588; skipped in mode 3 or when the object accepts.
extern "C" void fn_80201914(Rope* o, Actor* p, Pair* q)
{
    if (!p->Is(lbl_803C5CFC[0])) {
        if (o->mode == 3) return;
    } else {
        if (p->Test(o) & lbl_8040706C.bits) return;
    }
    o->mode = 0;
    IdList& l = o->hits;
    if (!q) return;
    if (o == q->a) {
        Touch* t = q->first;
        if (t) do {
            int n = l.count;
            if (n >= l.cap) break;
            l.ids[n] = t->b;
            l.count = n + 1;
            t = t->next;
        } while (t);
    } else if (o == q->b) {
        Touch* t = q->first;
        if (t) do {
            int n = l.count;
            if (n >= l.cap) break;
            l.ids[n] = t->a;
            l.count = n + 1;
            t = t->next;
        } while (t);
    }
}

#include "port/types.h"
#include "game/vtab.h"
struct Arena;
// A block taken from an arena; the vtable pointer follows at +0x10.
struct Block {
    GP(Arena) arena;
    S32 prev;
    S32 top, end;
};
struct BlockV : Block {
    virtual void D(int);   // destructor (2: destroy in place, 3: delete)
};
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 used;
    S32 last;
    U32 size;
    Block* At(const S32& off) { return (Block*)(base + off); }
    void Free(Block* n)
    {
        if (n->end == (S32)used) {
            last = n->prev;
            if (last == -1) used = 0;
            else {
                Block* t = At(last);
                used = t->end;
                t->top = used;
            }
        } else {
            Block* p = At(n->top);
            p->prev = n->prev;
            if (n->prev != -1) At(n->prev)->top = n->top;
        }
    }
};
struct Shape;
struct Contacts : BlockV {
    GP(Shape) a;
    GP(Shape) b;
    S32 count;
};
static inline void Release(BlockV* n)
{
    if (n) {
        if (n->arena) {
            n->D(2);
            n->arena->Free(n);
        } else
            n->D(3);
    }
}
// Collision groups of a shape.
struct Groups {
    U32 bits;
    bool Has(U32 m) const { return (m & bits) != 0; }
    bool Lacks(U32 m) const { return (m & ~bits) != 0; }
};
struct Shape {
    char pad[0x10];
    Groups groups;
    U32 with, withOther, without, withoutOther;
    U32 kind;
    bool Hits(const Shape* o) const
    {
        const Groups& g = o->groups;
        return (g.Has(with) || g.Lacks(withOther)) && !g.Has(without) && !g.Lacks(withoutOther);
    }
};
extern "C" {
int fn_8021EF84(Shape*, Shape*, GP(Contacts)*, void*);
int fn_802203CC(Shape*, Shape*, int, GP(Contacts)*, void*);
int fn_80222848(Shape*, Shape*, GP(Contacts)*, void*);
}
// Contacts of two collision shapes, or 0 when they do not touch.
extern "C" Contacts* fn_8021EC98(Shape* a, Shape* b, void* arena)
{
    if (a == b) return 0;
    if (!a->Hits(b)) return 0;
    if (!b->Hits(a)) return 0;
    GP(Contacts) out = 0;
    int ok;
    switch (a->kind << 1 | b->kind) {
    case 0: ok = fn_8021EF84(a, b, &out, arena); break;
    case 1: ok = fn_802203CC(b, a, 0, &out, arena); break;
    case 2: ok = fn_802203CC(a, b, 1, &out, arena); break;
    case 3: ok = fn_80222848(a, b, &out, arena); break;
    }
    if (!out) {
    fail:
        return 0;
    }
    if (!ok || !out->count) {
        Release(out);
        goto fail;
    }
    out->a = a;
    out->b = b;
    return out;
}

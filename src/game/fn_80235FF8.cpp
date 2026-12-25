// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" char lbl_8037FBC8[];
extern "C" GP(Vec3f) lbl_803A81F4[];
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
    char* Top() { return base + used; }
    void* Alloc(unsigned n)
    {
        if (used + n >= size) return 0;
        Block* p = (Block*)(base + used);
        p->prev = last;
        last = used;
        used += n;
        p->top = used;
        p->end = used;
        return p;
    }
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
struct Array : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(char) data;
    Array(Arena* a)
    {
        vt = lbl_8037FBC8;
        arena = a;
        cap = 0;
        count = 0;
        data = a->Top();
    }
    Array(int g)
    {
        vt = lbl_8037FBC8;
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
    void Clear() { count = 0; }
};
// throw(): the placement form can return 0, so the constructor call is guarded
inline Array* NewArray(Arena* a) { if (a) return new (a) Array(a); return new Array(5); }
struct Out { GP(Arena) arena; GP(Array) arr; };
static inline void Release(Array* a)
{
    BlockV* n = (BlockV*)(Block*)a;
    if (n) {
        if (n->arena) {
            n->D(2);
            n->arena->Free(n);
        } else
            n->D(3);
    }
}
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct Tri {
    char pad[0x14];
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
    Vec3f& P1() { return lbl_803A81F4[set][i18]; }
    Vec3f& P2() { return lbl_803A81F4[set][i1c.Get()]; }
};
extern "C" int fn_80236488(void* o, Vec3f* a, Vec3f* b, Out* h);
extern "C" int fn_80235FF8(char* o, Tri* e, Out* a)
{
    Release(a->arr);
    a->arr = NewArray(a->arena);
    if (!a->arr) return 0;
    a->arr->Clear();
    if (!fn_80236488(o, &e->P0(), &e->P1(), a) || !fn_80236488(o, &e->P1(), &e->P2(), a) || !fn_80236488(o, &e->P2(), &e->P0(), a)) {
        Release(a->arr);
        a->arr = 0;
        return 0;
    }
    return 1;
}

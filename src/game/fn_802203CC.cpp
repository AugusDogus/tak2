// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a5=0
#include "port/types.h"
#include "game/vtab.h"
extern "C" char lbl_8037FE78[];
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 used;
    S32 last;
    U32 size;
    void* Alloc(unsigned n);
};
// header of a block taken from the arena
struct Block { S32 h0, prev; U32 top, end; };
inline void* Arena::Alloc(unsigned n)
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
struct Rec {
    GP(Arena) arena;
    S32 h4, h8, hc;
    GP(char) vt;
    S32 f14, f18, f1c, f20, f24, f28, f2c, f30;
    Rec(Arena* a)
    {
        vt = lbl_8037FE78;
        arena = a;
        f14 = 0;
        f18 = 0;
        f1c = 0;
        f20 = 0;
        f24 = 0;
        f28 = 0;
        f30 = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
};
// throw(): the placement form can return 0, so the constructor call is guarded
inline Rec* NewRec(Arena* a) { if (a) return new (a) Rec(a); return new Rec(a); }
struct Other;
struct B { char pad[0x30]; VS1(a) virtual void* S1(Other*); virtual int S2(Rec*); };
struct Other { char pad[0x28]; GP(B) owner; S32 f2c; };
extern "C" void fn_80220564(Rec*, void*, int, int, Arena*);
extern "C" int fn_802203CC(B* t, Other* o, int a, GP(Rec)* out, Arena* ar)
{
    if (t == o->owner) return 0;
    void* x = t->S1(o);
    if (x) {
        *out = NewRec(ar);
        if (*out) {
            fn_80220564(*out, x, o->f2c, a, ar);
            return t->S2(*out);
        }
        t->S2(0);
    }
    return 0;
}

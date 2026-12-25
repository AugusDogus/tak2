#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_8037A2E0[], lbl_8037FDD0[], lbl_8037FE18[], lbl_803736A8[], lbl_8037FE90[], lbl_8037FE00[];
extern char lbl_8037FEF0[], lbl_8037FF08[], lbl_8037FDA0[], lbl_8037FDE8[], lbl_8037FD88[], lbl_8037FE60[];
extern U32 lbl_80407034, lbl_80406FE8, lbl_80407018, lbl_80406F9C, lbl_80406FDC, lbl_80406F94, lbl_80407050, lbl_80406FFC, lbl_80407048;
}
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Bump allocator. Every block starts with a BlockHead; blocks are given back in any order.
struct BlockHead { GP(void) arena; S32 prev; U32 top, end; };
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 used;
    S32 last;
    U32 size;
    void* Alloc(unsigned n)
    {
        if (used + n >= size) return 0;
        BlockHead* p = (BlockHead*)(base + used);
        p->prev = last;
        last = used;
        used += n;
        p->top = used;
        p->end = used;
        return p;
    }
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

// Collision shapes: 0 mesh, 1 oriented box, 2 sphere (world), 3 box, 4 sphere (local).
struct Shape { S32 type; };
struct Sphere : Shape {
    char pad4[0x18];
    F32 radius;
    S32 f20;
    GP(Vec3f) pos;
    const Vec3f& Center() const { return *pos; }
};
struct Ball : Shape {
    Vec3f center;
    F32 radius;
    const Vec3f& Center() const { return center; }
};
struct Bounds {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    bool Overlaps(const Bounds& o) const
    {
        return !(Lo().x > o.Hi().x) && !(Hi().x < o.Lo().x) && !(Lo().y > o.Hi().y) && !(Hi().y < o.Lo().y) &&
               !(Lo().z > o.Hi().z) && Hi().z >= o.Lo().z;
    }
};
struct BoxShape : Shape { Bounds box; };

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

struct MeshRef {
    S32 kind, f4, f8, fc, f10, f14;
    char pad18[8];
    GP(Arena) arena;
    char pad24[0x1c];
    MeshRef() { kind = 5; f4 = 0; f8 = 0; fc = 0; f10 = 0; f14 = 0; }
};
struct Tracker {
    S32 f0, f4, f8, fc, f10, f14;
    Tracker() { f0 = 0; fc = 0; f10 = 0; f14 = 0; }
};
struct Pair {
    GP(Arena) arena;
    S32 h4, h8, hc;
    GP(char) vt;
    S32 kind;
    GP(Shape) a;
    GP(Shape) b;
    Pair(Arena* ar, char* v, int k, Shape* x, Shape* y) { arena = ar; kind = k; vt = v; a = x; b = y; }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned, void* p) { return p; }
};
struct Pair0;
struct Pair1;
struct Pair2;
struct Pair3;
struct Pair4;
struct Pair5;
struct Pair6;
struct Pair8;
struct Pair9;
struct Pair10;
extern "C" {
int fn_801C14E8(void*);
int fn_80226984(Pair0*);
int fn_8022BB40(Pair2*);
void fn_802250D8(Pair1*);
int fn_8022961C(Pair3*);
void fn_802198D0(Pair5*);
void fn_8022411C(Pair4*);
int fn_8021912C(Pair6*);
int fn_802334F4(Pair9*);
void fn_8022615C(Pair8*);
int fn_80232E3C(Pair10*);
}
struct Pair0 : Pair {
    char pad20[0x14];
    S32 f34;
    char pad38[0x10];
    S32 f48, f4c;
    GP(Arena) f50;
    char pad54[8];
    char f5c[0x7f0 - 0x5c];
    Pair0(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037A2E0, 0, x, y) { fn_801C14E8(f5c); f50 = ar; f34 = 0; f48 = 0; }
    int Test() { return fn_80226984(this); }
};
struct Pair1 : Pair {
    U32 flags;
    S32 hit;
    char pad28[0x48];
    S32 f70;
    char pad74[0x20];
    Pair1(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FE18, 1, x, y) { f70 = 0; flags = 0; }
    int Test() { if (!(flags & lbl_80406FE8)) fn_802250D8(this); return hit; }
};
struct Pair2 : Pair {
    U32 flags;
    S32 hit;
    MeshRef mesh;
    Tracker track;
    char pad80[0x28];
    S32 fa8, fac;
    Pair2(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FDD0, 2, x, y) { mesh.arena = ar; fa8 = 0; fac = 0; flags = 0; }
    int Test() { if (!(flags & lbl_80407034)) fn_8022BB40(this); return hit; }
};
struct Pair3 : Pair {
    U32 flags;
    S32 hit;
    Vec3f pts[48];
    char pad[0x3e0 - 0x28 - 48 * 12];
    Pair3(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_803736A8, 3, x, y) { flags = 0; }
    int Quick()
    {
        if (!(flags & lbl_80407018)) {
            Vec3f d = ((Sphere*)(Shape*)a)->Center() - ((Sphere*)(Shape*)b)->Center();
            float r = ((Sphere*)(Shape*)a)->radius + ((Sphere*)(Shape*)b)->radius;
            hit = LenSq(d.Ref()) < r * r;
            flags |= lbl_80407018;
        }
        return hit;
    }
    int Test() { return fn_8022961C(this); }
};
struct Pair4 : Pair {
    U32 flags;
    S32 hit;
    char pad28[0x30];
    S32 f58;
    char pad5c[0x20];
    Pair4(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FE00, 4, x, y) { f58 = 0; flags = 0; }
    int Test() { if (!(flags & lbl_80406FDC)) fn_8022411C(this); return hit; }
};
struct Pair5 : Pair {
    U32 flags;
    S32 hit;
    MeshRef mesh;
    Tracker track;
    Pair5(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FE90, 5, x, y) { mesh.arena = ar; flags = 0; }
    int Test() { if (!(flags & lbl_80406F9C)) fn_802198D0(this); return hit; }
};
struct Pair6 : Pair {
    U32 flags;
    S32 hit;
    Pair6(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FEF0, 6, x, y) { flags = 0; }
    int Test() { return fn_8021912C(this); }
};
struct Pair7 : Pair {
    U32 flags;
    S32 hit;
    Pair7(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FF08, 7, x, y) { flags = 0; }
    int Test()
    {
        if (flags & lbl_80406F94) return hit;
        hit = 0;
        flags |= lbl_80406F94;
        return hit = ((BoxShape*)(Shape*)a)->box.Overlaps(((BoxShape*)(Shape*)b)->box);
    }
};
struct Pair8 : Pair {
    U32 flags;
    S32 hit;
    char pad28[0x40];
    S32 f68;
    char pad6c[0x20];
    Pair8(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FDE8, 8, x, y) { f68 = 0; flags = 0; }
    int Test() { if (!(flags & lbl_80406FFC)) fn_8022615C(this); return hit; }
};
struct Pair9 : Pair {
    U32 flags;
    S32 hit;
    MeshRef mesh;
    Tracker track;
    Pair9(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FDA0, 9, x, y) { mesh.arena = ar; flags = 0; }
    int Test() { if (!(flags & lbl_80407050)) fn_802334F4(this); return hit; }
};
struct Pair10 : Pair {
    U32 flags;
    S32 hit;
    char pad28[0x14];
    Pair10(Arena* ar, Shape* x, Shape* y) : Pair(ar, lbl_8037FD88, 10, x, y) { flags = 0; }
    int Quick()
    {
        if (!(flags & lbl_80407048)) {
            Vec3f d = ((Ball*)(Shape*)a)->Center() - ((Sphere*)(Shape*)b)->Center();
            float r = ((Ball*)(Shape*)a)->radius + ((Sphere*)(Shape*)b)->radius;
            hit = LenSq(d.Ref()) < r * r;
            flags |= lbl_80407048;
        }
        return hit;
    }
    int Test() { return fn_80232E3C(this); }
};
template <class T> inline T* NewPair(Arena* ar, Shape* x, Shape* y)
{
    if (ar) {
        T* p = (T*)ar->Alloc(sizeof(T));
        if (p) new (p) T(ar, x, y);
        return p;
    }
    return new T(ar, x, y);
}
template <class T> struct Make {
    static Pair* Do(Shape* x, Shape* y, Arena* ar)
    {
        T* p = NewPair<T>(ar, x, y);
        if (p) {
            if (p->Test()) return p;
            Release(p);
        }
        return 0;
    }
};
// same for the pairs with a cheap bounding test
template <class T> struct Make2 {
    static Pair* Do(Shape* x, Shape* y, Arena* ar)
    {
        T* p = NewPair<T>(ar, x, y);
        if (p) {
            if (p->Quick() && p->Test()) return p;
            Release(p);
        }
        return 0;
    }
};
// Picks the pair class from the two shape types and keeps the pair only when the shapes touch.
inline Pair* MakePair(Shape* x, Shape* y, Arena* ar)
{
    Shape *hi, *lo;
    if (x->type >= y->type) { hi = x; lo = y; } else { hi = y; lo = x; }
    switch (hi->type) {
    case 0: return 0;
    case 1:
        switch (lo->type) {
        case 0: return Make<Pair0>::Do(hi, lo, ar);
        }
        return 0;
    case 2:
        switch (lo->type) {
        case 0: return Make<Pair2>::Do(hi, lo, ar);
        case 1: return Make<Pair1>::Do(lo, hi, ar);
        case 2: return Make2<Pair3>::Do(hi, lo, ar);
        }
        return 0;
    case 3:
        switch (lo->type) {
        case 0: return Make<Pair5>::Do(hi, lo, ar);
        case 1: return Make<Pair4>::Do(lo, hi, ar);
        case 2: return Make<Pair6>::Do(hi, lo, ar);
        case 3: return Make<Pair7>::Do(hi, lo, ar);
        }
        return 0;
    case 4:
        switch (lo->type) {
        case 0: return Make<Pair9>::Do(hi, lo, ar);
        case 1: return Make<Pair8>::Do(lo, hi, ar);
        case 2: return Make2<Pair10>::Do(hi, lo, ar);
        case 3: return 0;
        case 4: return 0;
        }
    }
    return 0;
}
// Contact record: list node that owns one pair.
struct Rec {
    GP(Arena) arena;
    S32 h4, h8, hc;
    GP(char) vt;
    GP(Shape) a;
    GP(Shape) b;
    GP(void) head;   // the pair of a contact, or the first contact of a list
    GP(Rec) parent;
    S32 f24;
    GP(Rec) next;
    S32 f2c, f30;
    Rec(Arena* ar, Shape* x, Shape* y, Pair* p, int k)
    {
        arena = ar; vt = lbl_8037FE60; a = x; b = y; head = p; parent = 0; f24 = 0; next = 0; f2c = k; f30 = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    // throw(): the arena form can return 0, so the constructor call is guarded
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
    void Add(Rec* e, int flag)
    {
        Rec* h = (Rec*)(void*)head;
        e->parent = this;
        e->f24 = 0;
        e->next = h;
        e->f30 = flag;
        head = e;
    }
};
inline Rec* NewRec(Arena* ar, Shape* x, Shape* y, Pair* p, int k)
{
    return ar ? new (ar) Rec(ar, x, y, p, k) : new Rec(ar, x, y, p, k);
}
struct Node {
    virtual Shape* GetShape();
    virtual int Test(Pair*);
    virtual int Mark(int, Rec*);
    virtual Node* Next();
};
// Tests every shape below `a` against every shape below `b` and collects the contacts in `list`.
extern "C" void fn_80222A60(Rec* list, Node* a, Node* b, Arena* ar)
{
    Node* k;
    Shape* x = a->GetShape();
    if (!x) {
        while ((k = a->Next()) != 0) fn_80222A60(list, k, b, ar);
        return;
    }
    Shape* y = b->GetShape();
    if (!y) {
        a->Mark(0, 0);
        while ((k = b->Next()) != 0) fn_80222A60(list, a, k, ar);
        return;
    }
    Pair* p = MakePair(x, y, ar);
    if (!p) {
        a->Mark(1, 0);
        b->Mark(1, 0);
    } else if (a->Test(p) || b->Test(p)) {
        Release(p);
        a->Mark(2, 0);
        b->Mark(2, 0);
    } else {
        Rec* e = NewRec(ar, x, y, p, 1);
        if (!e) {
            Release(p);
            a->Mark(2, 0);
            b->Mark(2, 0);
            return;
        }
        list->Add(e, 1);
        a->Mark(3, e);
        b->Mark(3, e);
    }
    k = a->Next();
    if (k) {
        do {
            fn_80222A60(list, k, b, ar);
        } while ((k = a->Next()) != 0);
    } else {
        while ((k = b->Next()) != 0) fn_80222A60(list, a, k, ar);
    }
}

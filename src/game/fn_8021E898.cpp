// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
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
// Bump allocator with block headers.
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
// Growable array in an arena (grows at the arena's end) or on the heap.
template <class E> struct ArenaArray : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(E) data;
    ArenaArray(char* v, Arena* a)
    {
        vt = v;
        arena = a;
        cap = 0;
        count = 0;
        data = (E*)a->Top();
    }
    ArenaArray(char* v, int g)
    {
        vt = v;
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
    void Clear() { count = 0; }
    char* Extend(int size)
    {
        Arena* p = arena;
        unsigned old = p->used;
        unsigned top1 = old + size;
        if (top1 >= p->size) return 0;
        p->used = top1;
        top = p->used;
        end = p->used;
        return p->base + old;
    }
    bool Resize(int n)
    {
        E* nd = new E[n];
        if (!nd) return false;
        for (int i = 0; i < cap; i++) nd[i] = data[i];
        if (data) operator delete[](data);
        data = nd;
        cap = n;
        return true;
    }
    bool ExtendBy(int extra)
    {
        if (!Extend(extra * sizeof(E))) return false;
        cap += extra;
        return true;
    }
    E* Alloc(int n)
    {
        int extra = n + count - cap;
        if (extra > 0) {
            if (!arena) {
                int add = grow;
                while (add < extra) add += grow;
                if (!Resize(cap + add)) return 0;
            } else {
                if (!ExtendBy(extra)) return 0;
            }
        }
        E* d = data + count;
        count += n;
        return d;
    }
};
static inline void Release(Block* a)
{
    BlockV* n = (BlockV*)a;
    if (n) {
        if (n->arena) {
            n->D(2);
            n->arena->Free(n);
        } else
            n->D(3);
    }
}
// GCC 2.95 PowerPC va_list (va-ppc.h), va_arg for a word
typedef struct __va_list_tag {
    S8 gpr;
    S8 fpr;
    GP(char) overflow_arg_area;
    GP(char) reg_save_area;
} va_list[1];
#define va_start(AP, LAST) (__builtin_next_arg(LAST), *(AP) = *(struct __va_list_tag*)__builtin_saveregs())
#define va_arg(AP, T) __extension__ (*({ \
    register T* p; \
    if ((AP)->gpr + 1u <= 8) { \
        p = (T*)&((S32*)(AP)->reg_save_area)[(int)(AP)->gpr]; \
        (AP)->gpr += 1u; \
    } else if ((AP)->gpr < 8) { \
        (AP)->gpr = 8; \
        p = (T*)(AP)->overflow_arg_area; \
        (AP)->overflow_arg_area += sizeof(T); \
    } else { \
        p = (T*)(AP)->overflow_arg_area; \
        (AP)->overflow_arg_area += sizeof(T); \
    } \
    p; }))
extern "C" char lbl_803735D0[];
struct Shape;
typedef GP(Shape) ShapeP;
typedef ArenaArray<ShapeP> Shapes;
// throw(): the placement form can return 0, so the constructor call is guarded
static inline Shapes* NewShapes(Arena* a)
{
    if (a) return new (a) Shapes(lbl_803735D0, a);
    return new Shapes(lbl_803735D0, 5);
}
// Array of the shapes in the argument list (up to the first 0), or 0 when there are none.
extern "C" Shapes* fn_8021E898(Arena* arena, ...)
{
    va_list ap;
    Shapes* s = NewShapes(arena);
    if (!s) {
    fail:
        return 0;
    }
    s->Clear();
    va_start(ap, arena);
    Shape* x;
    while ((x = va_arg(ap, ShapeP)) != 0) {
        ShapeP* e = s->Alloc(1);
        if (!e) break;
        *e = x;
    }
    if (s->count <= 0) {
        Release(s);
        goto fail;
    }
    return s;
}

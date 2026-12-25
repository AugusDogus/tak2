#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
// Growable array that lives in an arena (bump allocator) or on the heap. Proved by fn_80230BC0.
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 cur;
    S32 last;
    U32 end;
};
template <class E> struct ArenaArray {
    GP(Arena) pool;
    S32 prev;
    U32 top, end;
    S32 vt;
    S32 grow, count, cap;
    GP(E) data;
    int Count() const { return count; }
    E& At(int i) { return data[i]; }
    char* Extend(int size)
    {
        Arena* p = pool;
        unsigned old = p->cur;
        unsigned top1 = old + size;
        if (top1 >= p->end) return 0;
        p->cur = top1;
        top = p->cur;
        end = p->cur;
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
            if (!pool) {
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

struct Edge { Vec3f a, b; };
struct Out { GP(Arena) arena; GP(ArenaArray<Edge>) arr; };
extern "C" void fn_801BDA74(const Vec3f*, const Vec3f*, int);
static inline int Eq(const Vec3f& p, const Vec3f& q) { return p.x == q.x && p.y == q.y && p.z == q.z; }
// Adds the edge a-b to the list unless it is already there in either direction; 0 when out of memory.
extern "C" int fn_80236488(void*, Vec3f* a, Vec3f* b, Out* o)
{
    for (int i = 0; i < o->arr->Count(); i++) {
        if (Eq(*a, o->arr->At(i).a) && Eq(*b, o->arr->At(i).b)) return 1;
        if (Eq(*b, o->arr->At(i).a) && Eq(*a, o->arr->At(i).b)) return 1;
    }
    Edge* e = o->arr->Alloc(1);
    if (!e) return 0;
    e->a = *a;
    e->b = *b;
    fn_801BDA74(a, b, 1);
    return 1;
}

// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a1=2
#include "port/types.h"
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
struct Pair { S32 a, b; };
struct O { char pad[0x14]; GP(ArenaArray<Pair>) edges; };
// Index of the edge a-b in the edge list, appended when it is new; -1 for a bad edge.
extern "C" int fn_8023723C(O* o, int a, int b)
{
    if (a < 0 || b < 0 || a == b) return -1;
    int lo, hi;
    if (a < b) {
        lo = a;
        hi = b;
    } else {
        lo = b;
        hi = a;
    }
    int n = o->edges->count;
    for (int i = 0; i < n; i++) {
        if (lo == o->edges->data[i].a && hi == o->edges->data[i].b) return i;
    }
    Pair* e = o->edges->Alloc(1);
    if (!e) return -1;
    e->a = lo;
    e->b = hi;
    return n;
}

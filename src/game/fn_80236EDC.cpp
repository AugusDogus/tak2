// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=1
#include "port/types.h"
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
struct Vtx { Vec3f pos; Vec3f normal; };
struct O { char pad[0x10]; GP(ArenaArray<Vtx>) verts; };
// Index of the vertex at pos in the vertex list, appended with its normal when it is new; -1 when there is no room.
extern "C" int fn_80236EDC(O* o, Vec3f* pos, Vec3f* normal)
{
    int n = o->verts->count;
    for (int i = 0; i < n; i++) {
        Vec3f d = *pos - o->verts->At(i).pos;
        if ((d * d).Ref().Sum() < 0.0001f) return i;
    }
    Vtx* v = o->verts->Alloc(1);
    if (!v) return -1;
    v->pos = *pos;
    v->normal = *normal;
    return n;
}

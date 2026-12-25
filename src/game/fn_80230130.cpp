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
struct Mesh;
extern "C" int fn_80236DB8(Mesh*);
struct Mesh {
    char pad[0x10];
    GP(ArenaArray<Vtx>) verts;
    int Count() const { if (verts) return verts->Count(); return 0; }
    Vtx& At(int i) const { return verts->At(i); }
    int Build() { return fn_80236DB8(this); }
};
struct Box {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    bool Contains(const Vec3f& p) const
    {
        return !(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z;
    }
};
static inline Vec3f MulCol(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct OBox {
    char pad[4];
    Box box;
    char pad1c[4];
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    bool Contains(const Vec3f& w) const { Vec3f p = MulCol(w - *pos, *rot); return box.Contains(p); }
};
struct O {
    char pad[0x18];
    GP(OBox) box;
    char pad1c[4];
    U32 flags;
    char pad24[4];
    Mesh mesh;
    char pad3c[0xac - 0x3c];
    GP(ArenaArray<Vec3f>) out;
};
extern "C" int fn_8022BB40(O*);
// Collects the mesh vertices that are inside the box.
extern "C" void fn_80230130(O* o)
{
    o->flags |= 0x10;
    if ((o->flags & 1) == 0) fn_8022BB40(o);
    if (!o->out) return;
    if (!o->mesh.Build()) return;
    int n = o->mesh.Count();
    for (int i = 0; i < n; i++) {
        Vec3f p = o->mesh.At(i).pos;
        if (o->box->Contains(p)) {
            Vec3f* d = o->out->Alloc(1);
            if (!d) return;
            *d = p;
        }
    }
}

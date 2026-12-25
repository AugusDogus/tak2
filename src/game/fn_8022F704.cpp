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
struct Edge { S32 a, b; };
struct Mesh;
extern "C" int fn_80236DB8(Mesh*);
extern "C" int fn_80237184(Mesh*);
struct Mesh {
    char pad[0x10];
    GP(ArenaArray<Vtx>) verts;
    GP(ArenaArray<Edge>) edges;
    int EdgeCount() const { if (edges) return edges->Count(); return 0; }
    Vtx& At(int i) const { return verts->At(i); }
    Edge& EdgeAt(int i) const { return edges->At(i); }
    Vec3f Pos(int i) const { return At(i).pos; }
    int Build() { return fn_80236DB8(this); }
    int BuildEdges() { return fn_80237184(this); }
};
static inline Vec3f Rows(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
// Clips [t0, t1] against one pair of box faces; f0 and f1 get the face numbers (axis * 2, + 1 for the positive side).
static inline int Slab(float d, float s, float h, int axis, S32& f0, F32& t0, S32& f1, F32& t1)
{
    if (!IsZero(d, __builtin_fabsf(s) + h)) {
        float lo = (s - h) / d;
        float hi = (s + h) / d;
        if (!(lo > hi)) {
            if (lo > t1 || hi < t0) return 0;
            if (!(lo <= t0)) { f0 = axis * 2; t0 = lo; }
            if (!(hi >= t1)) { f1 = axis * 2 + 1; t1 = hi; }
        } else {
            if (hi > t1 || lo < t0) return 0;
            if (!(hi <= t0)) { f0 = axis * 2 + 1; t0 = hi; }
            if (!(lo >= t1)) { f1 = axis * 2; t1 = lo; }
        }
    } else {
        if (__builtin_fabsf(s) > h) return 0;
    }
    return 1;
}
struct Bounds {
    Vec3f lo, hi;
    const Vec3f& Hi() const { return hi; }
    int Clip(const Vec3f& o, const Vec3f& d, S32& f0, F32& t0, S32& f1, F32& t1) const
    {
        if (Slab(d.x, -o.x, Hi().x, 0, f0, t0, f1, t1) &&
            Slab(d.y, -o.y, Hi().y, 1, f0, t0, f1, t1) &&
            Slab(d.z, -o.z, Hi().z, 2, f0, t0, f1, t1)) return 1;
        return 0;
    }
};
struct OBox {
    S32 type;
    Bounds box;
    F32 radius;
    GP(Mtx33) rot;
    GP(Vec3f) pos;
    // Line start + t * dir against the box: the two faces it crosses and their t.
    int Clip(const Vec3f& start, const Vec3f& dir, S32& f0, F32& t0, S32& f1, F32& t1) const
    {
        Vec3f o = Rows(start - *pos, *rot);
        Vec3f d = Rows(dir, *rot);
        t0 = -3.39e38f;
        t1 = 3.39e38f;
        return box.Clip(o, d, f0, t0, f1, t1);
    }
};
struct O {
    char pad[0x18];
    GP(OBox) box;
    char pad1c[4];
    U32 flags;
    char pad24[4];
    Mesh mesh;
    char pad40[0xa8 - 0x40];
    GP(ArenaArray<Vec3f>) out;
};
extern "C" int fn_8022BB40(O*);
// Collects the points where the edges of the mesh cross the surface of the box.
extern "C" void fn_8022F704(O* o)
{
    o->flags |= 8;
    if ((o->flags & 1) == 0) fn_8022BB40(o);
    if (!o->out) return;
    if (!o->mesh.Build()) return;
    if (!o->mesh.BuildEdges()) return;
    int n = o->mesh.EdgeCount();
    for (int i = 0; i < n; i++) {
        const Edge& e = o->mesh.EdgeAt(i);
        Vec3f p = o->mesh.At(e.a).pos;
        Vec3f q = o->mesh.Pos(e.b);
        Vec3f d;
        d = q - p;
        S32 f0, f1;
        F32 t0, t1;
        if (o->box->Clip(p, d, f0, t0, f1, t1)) {
            if (!(t0 < 0.0f) && !(t0 > 1.0f)) {
                Vec3f* v = o->out->Alloc(1);
                if (!v) return;
                *v = p + d * t0;
            }
            if (!(t1 < 0.0f) && !(t1 > 1.0f)) {
                Vec3f* v = o->out->Alloc(1);
                if (!v) return;
                *v = p + d * t1;
            }
        }
    }
}

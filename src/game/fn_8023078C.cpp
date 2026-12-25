#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct Pool {
    GP(char) base;
    S32 p4, p8;
    U32 cur;
    S32 p10;
    U32 end;
};
struct Tri { char d[0x5c]; };
struct TriArray {
    GP(Pool) pool;
    S32 p4;
    U32 top, end;
    S32 p10;
    S32 grow, count, cap;
    GP(GP(Tri)) data;
    char* Extend(int size)
    {
        Pool* p = pool;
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
        GP(Tri)* nd = PORT_NEW_ARR(GP(Tri), n);
        if (!nd) return false;
        for (int i = 0; i < cap; i++) nd[i] = data[i];
        if (data) operator delete[](data);
        data = nd;
        cap = n;
        return true;
    }
    bool ExtendBy(int extra)
    {
        if (!Extend(extra * 4)) return false;
        cap += extra;
        return true;
    }
    GP(Tri)* Alloc(int n)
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
        GP(Tri)* d = data + count;
        count += n;
        return d;
    }
};
struct Rect {
    F32 x0, y0, x1, y1;
    // Clips the segment p + t * d (seen from above) to the rectangle; false if it misses it.
    bool Clip(const Vec3f& p, const Vec3f& d, float& t0, float& t1) const
    {
        if (IsZero(d.x, 1.0f)) {
            if (p.x < x0 || p.x > x1) return false;
            t0 = -3.39e38f;
            t1 = 3.39e-38f; // sic: the original has the minus sign, so a ray without x movement only hits at the start
        } else {
            float inv = 1.0f / d.x;
            if (!(inv < 0.0f)) {
                t0 = (x0 - p.x) * inv;
                t1 = (x1 - p.x) * inv;
            } else {
                t0 = (x1 - p.x) * inv;
                t1 = (x0 - p.x) * inv;
            }
        }
        if (IsZero(d.z, 1.0f)) {
            return !(p.z < y0) && p.z <= y1;
        } else {
            float inv = 1.0f / d.z;
            float a, b;
            if (!(inv < 0.0f)) {
                a = (y0 - p.z) * inv;
                b = (y1 - p.z) * inv;
            } else {
                a = (y1 - p.z) * inv;
                b = (y0 - p.z) * inv;
            }
            if (a > t1 || !(b >= t0)) return false;
            if (!(a <= t0)) t0 = a;
            if (!(b >= t1)) t1 = b;
            return true;
        }
    }
};
struct Node {
    Rect box;
    GP(Node) child[4];
    GP(Tri) tris;
    U32 n;
};
// Collects the triangles of every quadtree node that the segment p + t * d (0 <= t <= 1) crosses in x and z.
extern "C" void fn_8023078C(Node* o, TriArray* out, Vec3f* p, Vec3f* d)
{
    float t0, t1;
    if (!o->box.Clip(*p, *d, t0, t1)) return;
    if (t0 > 1.0f) return;
    if (t1 < 0.0f) return;
    int n = o->n;
    if (n) {
        GP(Tri)* slot = out->Alloc(n);
        if (!slot) return;
        for (unsigned i = 0; i < o->n; i++) *slot++ = &o->tris[i];
    }
    if (o->child[0]) fn_8023078C(o->child[0], out, p, d);
    if (o->child[1]) fn_8023078C(o->child[1], out, p, d);
    if (o->child[2]) fn_8023078C(o->child[2], out, p, d);
    if (o->child[3]) fn_8023078C(o->child[3], out, p, d);
}

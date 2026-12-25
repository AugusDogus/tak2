#include "port/types.h"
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
    bool Overlaps(const Rect& o) const { return !(x1 < o.x0) && !(x0 > o.x1) && !(y0 > o.y1) && y1 >= o.y0; }
};
struct Node {
    Rect box;
    GP(Node) child[4];
    GP(Tri) tris;
    U32 n;
};
// Collects the triangles of every quadtree node whose box overlaps q.
extern "C" void fn_80230BC0(Node* o, TriArray* out, Rect* q)
{
    if (!o->box.Overlaps(*q)) return;
    int n = o->n;
    if (n) {
        GP(Tri)* slot = out->Alloc(n);
        if (!slot) return;
        for (unsigned i = 0; i < o->n; i++) *slot++ = &o->tris[i];
    }
    if (o->child[0]) fn_80230BC0(o->child[0], out, q);
    if (o->child[1]) fn_80230BC0(o->child[1], out, q);
    if (o->child[2]) fn_80230BC0(o->child[2], out, q);
    if (o->child[3]) fn_80230BC0(o->child[3], out, q);
}

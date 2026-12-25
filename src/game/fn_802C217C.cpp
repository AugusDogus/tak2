// Range of a contact along the normal N of a plane through P, over all shape pairs of the contact:
// *back = -(lowest support depth), *front = highest point above the plane.
#include "port/types.h"
#include "math/vec.h"
struct M33 : Mtx33 {
    M33() {}
    // *this times the transpose of b
    M33 MulT(const M33& b) const
    {
        M33 t;
        t.m[0] = m[0] * b.m[0] + m[1] * b.m[1] + m[2] * b.m[2];
        t.m[1] = m[0] * b.m[3] + m[1] * b.m[4] + m[2] * b.m[5];
        t.m[2] = m[0] * b.m[6] + m[1] * b.m[7] + m[2] * b.m[8];
        t.m[3] = m[3] * b.m[0] + m[4] * b.m[1] + m[5] * b.m[2];
        t.m[4] = m[3] * b.m[3] + m[4] * b.m[4] + m[5] * b.m[5];
        t.m[5] = m[3] * b.m[6] + m[4] * b.m[7] + m[5] * b.m[8];
        t.m[6] = m[6] * b.m[0] + m[7] * b.m[1] + m[8] * b.m[2];
        t.m[7] = m[6] * b.m[3] + m[7] * b.m[4] + m[8] * b.m[5];
        t.m[8] = m[6] * b.m[6] + m[7] * b.m[7] + m[8] * b.m[8];
        return t;
    }
};
struct M4 {
    F32 m[16];
    M4() {}
    void Set(M33 a)
    {
        m[0] = a.m[0]; m[1] = a.m[1]; m[2] = a.m[2]; m[3] = 0.0f;
        m[4] = a.m[3]; m[5] = a.m[4]; m[6] = a.m[5]; m[7] = 0.0f;
        m[8] = a.m[6]; m[9] = a.m[7]; m[10] = a.m[8]; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
static inline Vec3f Rows(const Vec3f& v, const Mtx33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Abs(const Vec3f& v) { return Vec3f(__builtin_fabsf(v.x), __builtin_fabsf(v.y), __builtin_fabsf(v.z)); }
struct Bounds {
    Vec3f lo, hi;
    const Vec3f& Lo() const { return lo; }
    const Vec3f& Hi() const { return hi; }
    bool Contains(const Vec3f& p) const
    {
        return !(p.x < Lo().x) && !(p.x > Hi().x) && !(p.y < Lo().y) && !(p.y > Hi().y) && !(p.z < Lo().z) && p.z <= Hi().z;
    }
    // Corner furthest against n
    Vec3f Lowest(const Vec3f& n) const
    {
        Vec3f s = hi;
        if (!(n.x >= 0.0f)) s.x = -s.x;
        if (!(n.y >= 0.0f)) s.y = -s.y;
        if (!(n.z >= 0.0f)) s.z = -s.z;
        return s;
    }
    // Corner furthest along n
    Vec3f Highest(const Vec3f& n) const
    {
        Vec3f s = hi;
        if (!(n.x <= 0.0f)) s.x = -s.x;
        if (!(n.y <= 0.0f)) s.y = -s.y;
        if (!(n.z <= 0.0f)) s.z = -s.z;
        return s;
    }
};
struct Box {
    S32 type;
    Bounds box;
    F32 radius;
    GP(M33) rot;
    GP(Vec3f) pos;
    bool Contains(const Vec3f& p) const { return box.Contains(Rows(p - *pos, *rot).Ref()); }
    const Vec3f& Pos() const { return *pos; }
    Vec3f Lowest(const Vec3f& n) const { return (box.Lowest(Rows(n, *rot)) * *rot).Ref() + Pos(); }
    Vec3f Highest(const Vec3f& n) const { return (box.Highest(Rows(n, *rot)) * *rot).Ref() + Pos(); }
};
// Lowest support point of the box with half extents `hi` against a plane: p a point of the plane, n its normal, both in box space.
static inline float Depth2(const Vec3f& hi, const Vec3f& p, const Vec3f& n) { return -Dot(hi, Abs(n).Ref()) - Dot(n, p); }
static inline float Depth(Box* b, const Vec3f& P, const Vec3f& N)
{
    return Depth2(b->box.hi, Rows(P - *b->pos, *b->rot), Rows(N, *b->rot));
}
struct PointArray {
    char pad[0x18];
    S32 count, cap;
    GP(Vec3f) data;
    int Count() const { return count; }
    const Vec3f& At(int i) const { return data[i]; }
};
struct Pair;
extern "C" {
extern S32 lbl_80407024, lbl_80407028, lbl_80407040, lbl_80407044;
void fn_80230130(Pair*);
void fn_8022F704(Pair*);
void fn_8022A118(Pair*, M4*, Vec3f*, Box*, int);   // in a2=16 a3=3
int Matrix__InvertOrthonormal(M4*, M4*);   // in a1=16 out a2=16
}
struct Pair {
    char pad[0x14];
    S32 kind;
    GP(Box) a;
    GP(Box) b;                  // kind 3
    U32 flags;
    char pad24[0x74 - 0x24];
    M4 rel;                     // kind 3
    S32 count;
    char padb8[0x178 - 0xb8];
    Vec3f points[48];
    // kind 2
    PointArray* Crossings() { if (!(flags & lbl_80407040)) fn_8022F704(this); return PORT_F(GP(PointArray), this, 0xa8); }
    PointArray* Vertices() { if (!(flags & lbl_80407044)) fn_80230130(this); return PORT_F(GP(PointArray), this, 0xac); }
    // kind 3
    void FindPoints()
    {
        if (!(flags & lbl_80407028)) {
            count = 0;
            if (!(flags & lbl_80407024)) {
                rel.Set(a->rot->MulT(*b->rot));
                flags |= lbl_80407024;
            }
            PORT_TEMP0(M4, inv);
            fn_8022A118(this, &rel, &a->box.hi, b, 8);
            Matrix__InvertOrthonormal(&rel, &inv);
            fn_8022A118(this, &inv, &b->box.hi, a, 0);
            flags |= lbl_80407028;
        }
    }
    int Count() { FindPoints(); return count; }
    const Vec3f* Point(int i) const
    {
        if (!(flags & lbl_80407028) || i < 0 || i >= count) return 0;
        return &points[i];
    }
};
struct Node { char pad[0x1c]; GP(Pair) pair; char pad20[8]; GP(Node) next; };
struct Contact { char pad[0x1c]; GP(Node) first; };
static inline void Raise(PointArray* v, const Vec3f& P, const Vec3f& N, F32* front)
{
    if (v) {
        int n = v->Count();
        for (int i = 0; i < n; i++) {
            float d = Dot(N, (v->At(i) - P).Ref());
            if (!(d <= *front)) *front = d;
        }
    }
}
extern "C" void fn_802C217C(Contact* c, Vec3f* pp, Vec3f* np, F32* back, F32* front)
{
    const Vec3f& P = *pp;
    const Vec3f& N = *np;
    *back = 0.0f;
    *front = 0.0f;
    if (!c) return;
    for (Node* n = c->first; n; n = n->next) {
        Pair* p = n->pair;
        float lo, hi;
        if (p->kind == 2) {
            lo = Depth(p->a, P, N);
            if (!(lo >= *back)) *back = lo;
            Raise(p->Vertices(), P, N, front);
            Raise(p->Crossings(), P, N, front);
        } else if (p->kind == 3) {
            Vec3f low = p->b->Lowest(N);
            int inA = p->a->Contains(low);
            Vec3f high = p->a->Highest(N);
            int inB = p->b->Contains(high);
            if (!inA || !inB) {
                hi = -3.39e38f;
                lo = 3.39e38f;
                int count = p->Count();
                for (int i = 0; i < count; i++) {
                    float d = Dot(N, *p->Point(i) - P);
                    if (!(d <= hi)) hi = d;
                    if (!(d >= lo)) lo = d;
                }
                if (inA) hi = Dot(N, low - P);
                else if (inB) lo = Dot(N, high - P);
            } else {
                hi = Dot(N, low - P);
                lo = Dot(N, high - P);
            }
            if (!(lo >= *back)) *back = lo;
            if (!(hi <= *front)) *front = hi;
        }
    }
    *back = -*back;
}

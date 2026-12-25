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
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void Zero(Vec3f& a) { a.x = 0.0f; a.y = 0.0f; a.z = 0.0f; }
static inline void Negate(Vec3f& a) { a = Vec3f(-a.x, -a.y, -a.z); }
struct Box {
    char pad[0x10];
    Vec3f half;
    F32 radius;
    GP(M33) rot;
    GP(Vec3f) pos;
};
struct BoxPair;
extern "C" {
extern S32 lbl_80407024, lbl_80407028, lbl_8040702C;     // flags: relative frame, contact points, axis
extern S32 lbl_80407040;                                 // flag: edge contacts
void fn_8022A118(BoxPair*, M4*, Vec3f*, Box*, int);
int Matrix__InvertOrthonormal(M4*, M4*);
void fn_8022AE00(BoxPair*);
}
// Pair of two shapes; kind 2 is a box and a mesh, kind 3 are two boxes.
struct PairBase {
    char pad[0x14];
    S32 kind;
};
struct BoxPair : PairBase {
    GP(Box) a;                           // +0x18
    GP(Box) b;                           // +0x1c
    U32 flags;                           // +0x20
    char pad24[0x74 - 0x24];
    M4 rel;                              // +0x74
    S32 count;                           // +0xb4
    char padb8[0x178 - 0xb8];
    Vec3f points[48];                    // +0x178
    Vec3f axis;                          // +0x3b8
    void Collide()
    {
        count = 0;
        if (!(flags & lbl_80407024)) {
            rel.Set(a->rot->MulT(*b->rot));
            flags |= lbl_80407024;
        }
        PORT_TEMP0(M4, inv);
        fn_8022A118(this, &rel, &a->half, b, 8);
        Matrix__InvertOrthonormal(&rel, &inv);
        fn_8022A118(this, &inv, &b->half, a, 0);
        flags |= lbl_80407028;
    }
    const Vec3f& Axis()
    {
        if (!(flags & lbl_8040702C)) {
            if (!(flags & lbl_80407028)) Collide();
            fn_8022AE00(this);
        }
        return axis;
    }
    int Count()
    {
        if (!(flags & lbl_80407028)) Collide();
        return count;
    }
    Vec3f* Point(int i)
    {
        if (!(flags & lbl_80407028) || i < 0 || i >= count) return 0;
        return &points[i];
    }
};
struct PointList { char pad[0x18]; S32 count, cap; GP(Vec3f) data; int Count() const { return count; } const Vec3f& At(int i) const { return data[i]; } };
// Walk over the mesh triangles that cut the box.
struct Iter { S32 i; Vec3f v[6]; U8 valid, fresh; S32 tri, p54; };
struct MeshPair : PairBase {
    char pad18[8];
    U32 flags;                           // +0x20
    char pad24[0xa8 - 0x24];
    GP(PointList) edges;                 // +0xa8
};
extern "C" {
Vec3f* fn_8022E5A8(MeshPair*);                           // contact axis
int fn_8022E6E0(MeshPair*, Iter*);  // out a2=16
int fn_8022E754(MeshPair*, Iter*, S32*, Vec3f*);  // in a2=16 out a3=3 out a4=3
void fn_8022F704(MeshPair*);
}
struct Node { char pad[0x1c]; GP(PairBase) pair; char pad20[8]; GP(Node) next; };
struct Contacts { char pad[0x1c]; GP(Node) head; };
// Collect up to max contact points of all pairs; returns the sum of the contact axes.
extern "C" Vec3f fn_802C1760(Contacts* o, int max, Vec3f* out, S32* count)
{
    *count = 0;
    Vec3f sum(0.0f, 0.0f, 0.0f);
    for (Node* n = o->head; n && *count < max; n = n->next) {
        PairBase* pair = n->pair;
        if (pair->kind == 2) {
            MeshPair* p = (MeshPair*)pair;
            sum += *fn_8022E5A8(p);
            PORT_TEMP0(Iter, it);
            if (fn_8022E6E0(p, &it)) {
                PORT_TEMP0(S32, id);
                while (fn_8022E754(p, &it, &id, &out[*count])) {
                    (*count)++;
                    if (*count >= max) return sum;
                }
            }
            if (!(p->flags & lbl_80407040)) fn_8022F704(p);
            PointList* l = p->edges;
            if (l) {
                int c = l->count;
                if (*count + c > max) c = max - *count;
                for (int i = 0; i < c; i++) {
                    out[(*count)++] = l->At(i);
                }
            }
        } else if (pair->kind == 3) {
            BoxPair* p = (BoxPair*)pair;
            Vec3f v = p->Axis();
            Vec3f d = *p->a->pos - *p->b->pos;
            if (!(Dot(v, v) >= 0.0001f)) v = d;
            if (!(Dot(v, d) >= 0.0f)) Negate(v);
            sum += v;
            int c = p->Count();
            if (*count + c > max) c = max - *count;
            for (int i = 0; i < c; i++) {
                out[(*count)++] = *p->Point(i);
            }
        }
    }
    return sum;
}

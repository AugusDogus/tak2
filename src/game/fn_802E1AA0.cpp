#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Box { Vec3f lo, hi; };
struct M4 {
    F32 m[16];
    M4& operator=(const M4& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        m[12] = o.m[12]; m[13] = o.m[13]; m[14] = o.m[14]; m[15] = o.m[15];
        return *this;
    }
    // Direction into the frame of the matrix.
    Vec3f Local(const Vec3f& v) const {
        return Vec3f(v.x * m[0] + v.y * m[1] + v.z * m[2],
                     v.x * m[4] + v.y * m[5] + v.z * m[6],
                     v.x * m[8] + v.y * m[9] + v.z * m[10]);
    }
};
inline Vec3f operator-(const Vec3f& a, float k) { return Vec3f(a.x - k, a.y - k, a.z - k); }
inline Vec3f operator+(const Vec3f& a, float k) { return Vec3f(a.x + k, a.y + k, a.z + k); }
inline Vec3f operator*(const Vec3f& v, const M4& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
struct Part;
struct Driver { VS3(a) virtual void Moved(Part* o); VS1(b) virtual void Place(Part* o); };
struct Node { char pad[0x4]; Vec3f center; F32 radius; Box box; };
struct Split { GP(Node) n[2]; union { GP(Node) node; F32 side; } last; F32 side1; };
struct Part {
    U8 b0, flags;
    U16 kind;
    char pad4[0x10 - 4];
    M4 mtx;                     // +0x10
    Vec3f center;               // +0x50
    F32 radius;                 // +0x5c
    Box box;                    // +0x60
    union { GP(Driver) driver; GP(Node) node; GP(Split) split; } u;     // +0x78
    Node* Current() const {
        float zero = 0.0f;
        if (!(kind & 4)) return u.node;
        Split* s = u.split;
        if (!(zero >= s->last.side)) return s->n[0];
        if (!(zero >= s->side1)) return s->n[1];
        return s->last.node;
    }
    void MoveBounds() {
        if (flags & 0x20) {
            u.driver->Moved(this);
        } else {
            Node* n = Current();
            if (n) {
                center = n->center * mtx;
                box.lo = center - radius;
                box.hi = center + radius;
            }
        }
    }
};
struct Layer { S32 f0, kind; char pad[0x40]; Vec3f dir, local; };
struct Water {
    char pad[0x4c];
    M4 inverse;                 // +0x4c
    GP(Part) part;              // +0x8c
    char pad2[0x120 - 0x90];
    S32 count;                  // +0x120
    Layer layers[6];
};
extern "C" int fn_8020E6CC(const M4*, M4*);
extern "C" void fn_802E1AA0(Water* o, const M4* m)
{
    if (!o->part)
        return;
    o->part->mtx = *m;
    fn_8020E6CC(&o->part->mtx, &o->inverse);
    o->part->MoveBounds();
    for (int i = 0; i < o->count; i++) {
        if (o->layers[i].kind == 1)
            o->layers[i].local = m->Local(o->layers[i].dir);
    }
}

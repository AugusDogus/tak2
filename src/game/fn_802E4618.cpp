#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Box { Vec3f lo, hi; };
struct M4 {
    F32 m[16];
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f; m[3] = 0.0f;
        m[4] = 0.0f; m[5] = 1.0f; m[6] = 0.0f; m[7] = 0.0f;
        m[8] = 0.0f; m[9] = 0.0f; m[10] = 1.0f; m[11] = 0.0f;
        m[12] = 0.0f; m[13] = 0.0f; m[14] = 0.0f; m[15] = 1.0f;
    }
};
inline Vec3f operator*(const Vec3f& v, const M4& M) {
    return Vec3f(v.x * M.m[0] + v.y * M.m[4] + v.z * M.m[8] + M.m[12],
                 v.x * M.m[1] + v.y * M.m[5] + v.z * M.m[9] + M.m[13],
                 v.x * M.m[2] + v.y * M.m[6] + v.z * M.m[10] + M.m[14]);
}
extern "C" {
Vec3f fn_8026FCB8(Box*);                    // centre of a box
void fn_8026FF48(Box*, Box*, M4*);          // box transformed by a matrix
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
    void UpdateBounds() {
        if (flags & 0x20) {
            u.driver->Place(this);
        } else {
            Node* n = Current();
            if (n) {
                fn_8026FF48(&n->box, &box, &mtx);
                center = fn_8026FCB8(&box);
                radius = (center - box.lo).Ref().Length();
            }
        }
    }
};
struct Mesh;
struct Water {
    char p0[4];
    Vec3f center;               // +4
    F32 radius;                 // +0x10
    Box box;                    // +0x14
    char pad[0x8c - 0x2c];
    GP(Part) part;              // +0x8c
    char pad90[4];
    S32 w, h;                   // +0x94
    F32 dx, dy;                 // +0x9c
    char pada4[0xcc - 0xa4];
    GP(void) buf;               // +0xcc
    S32 fd0;                    // +0xd0
};
extern "C" {
void* fn_801BA0CC(int, int);
int fn_801BD8DC(Water*, Part*, void*, int);
}
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
extern "C" int fn_802E4618(Water* o, int p1, int p2)
{
    o->part = (Part*)fn_801BA0CC(0xb0, 8);
    o->buf = fn_801BA0CC(0x40, 8);
    o->box.lo.Set(0.0f, 0.0f, -1.0f);
    o->box.hi.Set((float)o->w * o->dx, (float)o->h * o->dy, 1.0f);
    o->center = fn_8026FCB8(&o->box);
    o->radius = Max((float)o->w * o->dx, (float)o->h * o->dy);
    fn_801BD8DC(o, o->part, o->buf, 1);
    o->part->flags |= 1;
    o->part->kind |= 0x2000;
    if (p1) {
        o->part->kind |= 8;
        o->part->flags |= 0x82;
        o->part->kind |= 0x400;
    }
    if (!p2)
        o->part->kind |= 1;
    if (!o->fd0)
        o->part->kind |= 0x80;
    o->part->mtx.SetIdentity();
    o->part->UpdateBounds();
    return 1;
}

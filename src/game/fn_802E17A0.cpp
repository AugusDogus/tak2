#include "port/types.h"
#include "game/vtab.h"
#include "math/vec.h"
struct Box { Vec3f lo, hi; };
struct M4 { F32 m[16]; };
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
struct Cell { char pad[0x4c]; Vec3f pos; char pad2[0xe0 - 0x58]; };
struct Water {
    char p0[4];
    Vec3f center;               // +4
    F32 radius;                 // +0x10
    Box box;                    // +0x14
    char pad[0x8c - 0x2c];
    GP(Part) part;              // +0x8c
    GP(Cell) cells;
    S32 w, h;
};
extern "C" {
void Profiler_Start(int);
void Profiler_Stop(int);
void AABB__SetEmpty(Box*);
void fn_8026FA30(Box*, Vec3f*);
}
extern "C" void fn_802E17A0(Water* o)
{
    Profiler_Start(0xf);
    AABB__SetEmpty(&o->box);
    for (int i = 1; i < o->w * o->h; i++)
        fn_8026FA30(&o->box, &o->cells[i].pos);
    o->center = fn_8026FCB8(&o->box);
    o->radius = (o->center - o->box.lo).Length();
    o->part->center = o->center * o->part->mtx;
    o->part->UpdateBounds();
    Profiler_Stop(0xf);
}

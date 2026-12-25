#include "port/types.h"
#include "math/vec.h"
struct Edge { S32 a, b; };
extern "C" {
extern Edge lbl_803A8104[12];             // the 12 edges of a box as corner index pairs
void fn_801BDA74(const Vec3f*, const Vec3f*, int);     // debug line
}
struct Extents { F32 half, z1, z0, y1, y0; };
struct Box {
    char p0[0x30];
    GP(Extents) ext;
};
struct Obj { char p0[0x34]; Vec3f pos; Mtx33 rot; char p64[0x22c - 0x64]; Box box; };
struct Shape { char p0[0x5c]; F32 scale; };
struct Phys { GP(Shape) shape; char p4[0x4c4]; U32 count; U32 Count() const { return count; } };
struct Point { F32 z, x; };
struct State {
    GP(Obj) pl; char p4[0x124];
    Phys phys;
    char p5f4[0x27e0 - 0x5f4];
    GP(Point) pts;
    char p27e4[0x2840 - 0x27e4];
    F32 height;
    Vec3f pos;
    float PX(unsigned i) const { return pts[i].x; }
    float PZ(unsigned i) const { return pts[i].z; }
    const Point& Nth(unsigned n) const { const Point* p = pts - 1; return p[n]; }   // counted from 1
    char p2850[0x28d8 - 0x2850];
    F32 sink;
};
static inline float X(const Vec3f& v) { return v.x; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Y(const Vec3f& v) { return v.y; }
// Debug drawing of the player state's collision shapes: the box of the object (half width, two z and two y values) as 12
// lines of colour 5, and the footprint polygon (pts, scaled by the shape) as a prism between two heights in colour 2.
extern "C" void fn_8013C9B0(State* s)
{
    Vec3f c[8];
    Box* b = &s->pl->box;
    { float x = -b->ext->half, y = b->ext->y0, z = b->ext->z0; c[0].Set(x, y, z); }
    { float x = b->ext->half, y = b->ext->y0, z = b->ext->z0; c[1].x = x; c[1].y = y; c[1].z = z; }
    { float x = -b->ext->half, y = b->ext->y0, z = b->ext->z1; c[2].x = x; c[2].y = y; c[2].z = z; }
    { float x = b->ext->half, y = b->ext->y0, z = b->ext->z1; c[3].x = x; c[3].y = y; c[3].z = z; }
    { float x = -b->ext->half, y = b->ext->y1, z = b->ext->z0; c[4].x = x; c[4].y = y; c[4].z = z; }
    { float x = b->ext->half, y = b->ext->y1, z = b->ext->z0; c[5].x = x; c[5].y = y; c[5].z = z; }
    { float x = -b->ext->half, y = b->ext->y1, z = b->ext->z1; c[6].x = x; c[6].y = y; c[6].z = z; }
    { float x = b->ext->half, y = b->ext->y1, z = b->ext->z1; c[7].x = x; c[7].y = y; c[7].z = z; }
    int i;
    for (i = 0; i < 8; i++) c[i] = c[i] * s->pl->rot + s->pl->pos;
    for (unsigned e = 0; e < 12; e++) fn_801BDA74(&c[lbl_803A8104[e].a], &c[lbl_803A8104[e].b], 5);
    Vec3f lo[2];
    Vec3f hi[2];
    lo[1].y = lo[0].y = Y(s->pos);
    hi[1].y = hi[0].y = Y(s->pos) - s->sink + s->height;
    hi[0].x = lo[0].x = X(s->pl->pos) + s->phys.shape->scale * s->Nth(s->phys.Count()).x;
    hi[0].z = lo[0].z = Z(s->pl->pos) + s->phys.shape->scale * s->Nth(s->phys.Count()).z;
    for (unsigned k = 0; k < s->phys.Count(); k++) {
        hi[1].x = lo[1].x = X(s->pl->pos) + s->phys.shape->scale * s->PX(k);
        hi[1].z = lo[1].z = Z(s->pl->pos) + s->phys.shape->scale * s->PZ(k);
        fn_801BDA74(&lo[0], &lo[1], 2);
        fn_801BDA74(&hi[0], &hi[1], 2);
        fn_801BDA74(&lo[1], &hi[1], 2);
        lo[0] = lo[1];
        hi[0] = hi[1];
    }
}

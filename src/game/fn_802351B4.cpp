#include "port/types.h"
// out a2=0
#include "math/vec.h"
#include "game/alloc.h"
struct Arena;
struct Tri;
struct Block {
    GP(Arena) arena;
    S32 prev;
    S32 top, end;
};
struct Arena {
    GP(char) base;
    S32 p4, p8;
    U32 used;
    S32 last;
    U32 size;
    char* Top() { return base + used; }
    void* Alloc(unsigned n)
    {
        if (used + n >= size) return 0;
        Block* p = (Block*)(base + used);
        p->prev = last;
        last = used;
        used += n;
        p->top = used;
        p->end = used;
        return p;
    }
};
extern "C" char lbl_8037FC60[];
// Growable array of triangle pointers in an arena or on the heap.
struct TriArray : Block {
    GP(char) vt;
    S32 grow, count, cap;
    GP(GP(Tri)) data;
    TriArray(Arena* a)
    {
        vt = lbl_8037FC60;
        arena = a;
        cap = 0;
        count = 0;
        data = (GP(Tri)*)a->Top();
    }
    TriArray(int g)
    {
        vt = lbl_8037FC60;
        arena = 0;
        cap = 0;
        count = 0;
        grow = g;
        data = 0;
    }
#ifdef TAK2_HOST
    void* operator new(size_t n) { return port_alloc(n, 0); }
    void* operator new(size_t n, Arena* a) throw() { return a->Alloc(n); }
#else
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, Arena* a) throw() { return a->Alloc(n); }
#endif
    void Clear() { count = 0; }
};
static inline TriArray* NewTriArray(Arena* a) { if (a) return new (a) TriArray(a); return new TriArray(5); }
struct Rect {
    F32 x0, z0, x1, z1;
    void SetSegment(const Vec3f& o, const Vec3f& d)
    {
        if (!(d.x < 0.0f)) {
            x0 = o.x;
            x1 = o.x + d.x;
        } else {
            x0 = o.x + d.x;
            x1 = o.x;
        }
        if (!(d.z < 0.0f)) {
            z0 = o.z;
            z1 = o.z + d.z;
        } else {
            z0 = o.z + d.z;
            z1 = o.z;
        }
    }
};
struct Box3 { Vec3f lo, hi; };
// Query volume: 1 segment, 2 box.
struct Volume {
    S32 kind;
    Rect rect;
    Vec3f org, dir;
    Box3 box;
    S32 f44;
    void Flatten();
};
struct Part { char pad[0x10c]; GP(Part) next; };
extern "C" {
void TerrainQuadtree__QueryLine(Part*, TriArray*, Vec3f*, Vec3f*);
void TerrainQuadtree__QueryRect(Part*, TriArray*, Rect*);
void Rect__SetFromAabbXZ(Rect*, Box3*);
}
inline void Volume::Flatten()
{
    if (!kind) return;
    switch (kind) {
    case 1:
        rect.SetSegment(org, dir);
        break;
    case 2:
        Rect__SetFromAabbXZ(&rect, &box);
        break;
    }
}
struct Collector {
    S32 f0;
    GP(Arena) arena;
    GP(TriArray) tris;
    S32 cursor;
    bool Collect(Part* p, Volume* v)
    {
        tris = NewTriArray(arena);
        if (!tris) return false;
        tris->Clear();
        if (v->kind == 1) {
            for (; p; p = p->next) TerrainQuadtree__QueryLine(p, tris, &v->org, &v->dir);
        } else {
            v->Flatten();
            for (; p; p = p->next) TerrainQuadtree__QueryRect(p, tris, &v->rect);
        }
        cursor = -1;
        return true;
    }
};
struct Shape { char pad[0x30]; virtual int GetVolume(Volume* v); };
struct Stage {
    char pad[0x34];
    S32 iter[2];
    GP(Part) parts;
    char pad40[0xc];
    Collector col;
};
// Collects the triangles of the stage near the shape; returns the iterator interface at +0x34.
extern "C" void* fn_802351B4(Stage* o, Shape* e)
{
    Volume v;
    if (!e || !e->GetVolume(&v) || !o->col.Collect(o->parts, &v)) return 0;
    return o->iter;
}

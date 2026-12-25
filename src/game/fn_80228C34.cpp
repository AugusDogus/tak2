// ppcdiff-run: PPC_FEWVALS=3 PPC_CMPVALS=1 PPC_POKE=a1+0x18=0x81000000,0x8100001c=0xf,0x81000020=0x3f000000,0x81000024=0x3fc00000,a1+0x1c=0x82000000,0x82000008=0x83000000,0x83000604=2,0x8300060c=0
// ppcdiff-run: PPC_FEWVALS=3
// ppcdiff-run: PPC_RANDDATA=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_FEWVALS=4 PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
struct Tri;
struct Box;
struct Rec;
struct Tracker;
extern "C" {
extern GP(Vec3f) lbl_803A81F4[];
extern const U32 lbl_80406FB4, lbl_80406FB8, lbl_80406FD0;
int fn_80231B58(Box* box, Rec* rec, int filter);   // sets the swept box up for a record; 0: no overlap
Tri* fn_80232068(Box* box, int stamp);             // next triangle of the current record
int fn_80236A28(Tri* tri, Vec3f* p);               // point in triangle
}
// A block taken from an arena.
struct Arena;
struct Block {
    GP(Arena) arena;
    S32 prev;
    S32 top, end;
};
struct T24 { unsigned char b0, b1, b2; int Get() const { return b0 | (b1 << 8) | (b2 << 16); } };
struct Tri {
    S32 stamp, f4;
    Vec3f n;
    S32 i14, i18;
    T24 i1c;
    unsigned char set;
    Vec3f N() const { return n; }
    Vec3f& P0() { return lbl_803A81F4[set][i14]; }
};
// Two Ref() levels: the second one is what lets the loop pass keep the address of the product in a register.
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Ref().Sum(); }
struct Ray {
    S32 type;
    Vec3f start, dir;
    U32 flags;
    F32 t0, t1, t;
    GP(Tracker) owner;
    static bool Has(U32 v, U32 f) { return (v & f) != 0; }
    Vec3f At(float s) const { Vec3f r = start + dir * s; return r; }
    bool InRange(float s) const
    {
        switch (flags & lbl_80406FD0) {
        case 0: return false;
        case 1: return s >= t0;
        case 2: return s <= t1;
        default: return s >= t0 && s <= t1;
        }
    }
    bool PlaneT(const Vec3f& n, const Vec3f& p, F32* out) const
    {
        float den = Dot(n, dir);
        U32 f = flags;
        if ((!Has(f, lbl_80406FB4) && den <= 0.0f) || (!Has(f, lbl_80406FB8) && den >= 0.0f)) return false;
        float num = Dot(n, (p - start).Ref());
        *out = num;
        if (IsZero(den, num)) return false;
        *out = *out / den;
        return InRange(*out);
    }
    bool HitPlane(Vec3f n, const Vec3f& p, F32* out, Vec3f* pos) const
    {
        if (!PlaneT(n, p, out)) return false;
        *pos = start + dir * *out;
        return true;
    }
};
// Cells of the world grid: up to 32 records each.
struct Rec {
    U32 mask;
    S32 f4[6];
    S32 key;
    S32 f20[4];
    S32 Key() const { return key; }
};
struct CellHead { U32 mask; };
struct Cell {
    GP(CellHead) head;
    Rec recs[32];
    S32 count, f608;
    GP(Cell) next;
    bool Active(const Rec* r) const { return (r->mask & head->mask) != 0; }
};
struct World { S32 f0, f4; GP(Cell) first; };
struct Box {
    Vec3f a, b;
    char p18[0x774 - 0x18];
    S32 walk[6];
    void Set(const Vec3f& p, const Vec3f& q) { a = p; b = q; }
};
// Walks the triangles of one cell.
struct CellWalk {
    S32 filter;
    GP(Cell) cell;
    S32 idx;
    Box box;
    bool First(Cell* c)
    {
        cell = c;
        idx = 0;
        while (idx < cell->count) {
            Rec* r = &cell->recs[idx];
            if (cell->Active(r) && fn_80231B58(&box, r, filter)) return true;
            idx++;
        }
        return false;
    }
    Tri* Next()
    {
        Tri* t = fn_80232068(&box, cell->recs[idx].Key());
        if (t) return t;
        while (++idx < cell->count) {
            Rec* r = &cell->recs[idx];
            if (cell->Active(r) && fn_80231B58(&box, r, filter)) {
                t = fn_80232068(&box, r->key);
                if (t) return t;
            }
        }
        return 0;
    }
};
// Walks the triangles of all cells.
struct WorldWalk {
    GP(Cell) cell;
    CellWalk in;
    bool Valid() const { return cell != 0; }
    void SetSegment(const Vec3f& a, const Vec3f& b) { in.box.Set(a, b); }
    bool First(World* w)
    {
        cell = w->first;
        while (cell) {
            if (in.First(cell)) break;
            cell = cell->next;
        }
        return Valid();
    }
    Tri* Next()
    {
        Tri* t = in.Next();
        while (!t) {
            cell = cell->next;
            if (!cell) break;
            if (in.First(cell)) t = in.Next();
        }
        return t;
    }
};
struct Hits { S32 arena; GP(void) list; };   // triangles found so far
extern "C" {
void fn_80235FE8(World* w, GP(Arena) a, Hits* h);   // starts the list
int fn_80235FF8(World* w, Tri* t, Hits* h);         // adds the triangle's edges, 0: failed
void fn_80236398(World* w, Hits* h);                // releases the list
}
struct Tracker : Block {
    GP(char) vt;
    S32 f14;
    GP(Ray) ray;
    GP(World) world;
    char p20[0x4c - 0x20];
    WorldWalk walk;

    bool Start(const Vec3f& a, const Vec3f& b)
    {
        walk.SetSegment(a, b);
        return walk.First(world);
    }
};
// Sweeps the ray through the world cells and passes every triangle it hits on to the hit list.
extern "C" void fn_80228C34(Tracker* o)
{
    if (!o->Start(o->ray->At(o->ray->t0), o->ray->At(o->ray->t1))) return;
    PORT_TEMP0(Hits, h);
    fn_80235FE8(o->world, o->arena, &h);
    Tri* tri;
    while ((tri = o->walk.Next()) != 0) {
        F32 t;
        PORT_TEMP0(Vec3f, pos);
        if (o->ray->HitPlane(tri->N(), tri->P0(), &t, &pos) && fn_80236A28(tri, &pos)) {
            if (!fn_80235FF8(o->world, tri, &h)) return;
        }
    }
    fn_80236398(o->world, &h);
}
